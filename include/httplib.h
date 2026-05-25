//
//  httplib.h - A C++ header-only HTTP/HTTPS library
//  https://github.com/yhirose/cpp-httplib
//  MIT License - Simplified single-header version for this project
//

#ifndef CPPHTTPLIB_HTTPLIB_H
#define CPPHTTPLIB_HTTPLIB_H

#define CPPHTTPLIB_VERSION "0.14.0"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstring>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <regex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <fstream>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET socket_t;
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fstream>
typedef int socket_t;
#define INVALID_SOCKET (-1)
#define closesocket close
#endif

namespace httplib {

using Headers = std::multimap<std::string, std::string>;
using Params = std::multimap<std::string, std::string>;

struct Request {
    std::string method;
    std::string path;
    Headers headers;
    std::string body;
    Params params;
    
    bool has_param(const std::string& key) const {
        return params.find(key) != params.end();
    }
    
    std::string get_param_value(const std::string& key, size_t id = 0) const {
        auto it = params.find(key);
        std::advance(it, id);
        return it != params.end() ? it->second : "";
    }
};

struct Response {
    int status = -1;
    Headers headers;
    std::string body;
    
    void set_content(const std::string& s, const std::string& content_type) {
        body = s;
        headers.emplace("Content-Type", content_type);
    }
    
    void set_header(const std::string& key, const std::string& val) {
        headers.emplace(key, val);
    }
};

using Handler = std::function<void(const Request&, Response&)>;

class Server {
public:
    Server() : svr_sock_(INVALID_SOCKET), is_running_(false) {
#ifdef _WIN32
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
    }
    
    ~Server() {
        stop();
#ifdef _WIN32
        WSACleanup();
#endif
    }
    
    Server& Get(const std::string& pattern, Handler handler) {
        get_handlers_[pattern] = handler;
        return *this;
    }
    
    Server& Post(const std::string& pattern, Handler handler) {
        post_handlers_[pattern] = handler;
        return *this;
    }
    
    Server& Options(const std::string& pattern, Handler handler) {
        options_handlers_[pattern] = handler;
        return *this;
    }
    
    void set_base_dir(const std::string& dir) {
        base_dir_ = dir;
    }
    
    bool listen(const std::string& host, int port) {
        svr_sock_ = socket(AF_INET, SOCK_STREAM, 0);
        if (svr_sock_ == INVALID_SOCKET) return false;
        
        int opt = 1;
        setsockopt(svr_sock_, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
        
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        addr.sin_addr.s_addr = INADDR_ANY;
        
        if (bind(svr_sock_, (sockaddr*)&addr, sizeof(addr)) < 0) {
            closesocket(svr_sock_);
            return false;
        }
        
        if (::listen(svr_sock_, 5) < 0) {
            closesocket(svr_sock_);
            return false;
        }
        
        is_running_ = true;
        std::cout << "Server running at http://" << host << ":" << port << std::endl;
        
        while (is_running_) {
            sockaddr_in client_addr;
            socklen_t client_len = sizeof(client_addr);
            socket_t client = accept(svr_sock_, (sockaddr*)&client_addr, &client_len);
            if (client != INVALID_SOCKET) {
                std::thread(&Server::handle_client, this, client).detach();
            }
        }
        return true;
    }
    
    void stop() {
        is_running_ = false;
        if (svr_sock_ != INVALID_SOCKET) {
            closesocket(svr_sock_);
            svr_sock_ = INVALID_SOCKET;
        }
    }

private:
    socket_t svr_sock_;
    std::atomic<bool> is_running_;
    std::string base_dir_;
    std::map<std::string, Handler> get_handlers_;
    std::map<std::string, Handler> post_handlers_;
    std::map<std::string, Handler> options_handlers_;

    void handle_client(socket_t client) {
        char buffer[4096] = {0};
        int bytes = recv(client, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) { closesocket(client); return; }

        Request req;
        Response res;
        res.status = 200;

        std::istringstream stream(buffer);
        stream >> req.method >> req.path;

        // Parse query string
        size_t qpos = req.path.find('?');
        if (qpos != std::string::npos) {
            std::string query = req.path.substr(qpos + 1);
            req.path = req.path.substr(0, qpos);
            std::istringstream qs(query);
            std::string pair;
            while (std::getline(qs, pair, '&')) {
                size_t eq = pair.find('=');
                if (eq != std::string::npos) {
                    req.params.emplace(pair.substr(0, eq), pair.substr(eq + 1));
                }
            }
        }

        // Find Content-Length and body
        std::string header_str(buffer);
        size_t body_start = header_str.find("\r\n\r\n");
        if (body_start != std::string::npos) {
            req.body = header_str.substr(body_start + 4);
            // Trim any trailing null characters or whitespace
            while (!req.body.empty() && (req.body.back() == '\0' || req.body.back() == '\r' || req.body.back() == '\n')) {
                req.body.pop_back();
            }
        }


        // Add CORS headers
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");

        // Route request
        bool handled = false;
        if (req.method == "OPTIONS") {
            res.status = 200;
            handled = true;
        } else if (req.method == "GET") {
            for (auto& [pattern, handler] : get_handlers_) {
                if (req.path == pattern || match_pattern(pattern, req.path)) {
                    handler(req, res);
                    handled = true;
                    break;
                }
            }
            if (!handled && !base_dir_.empty()) {
                handled = serve_file(req.path, res);
            }
        } else if (req.method == "POST") {
            for (auto& [pattern, handler] : post_handlers_) {
                if (req.path == pattern) {
                    handler(req, res);
                    handled = true;
                    break;
                }
            }
        }

        if (!handled) {
            res.status = 404;
            res.set_content("Not Found", "text/plain");
        }

        send_response(client, res);
        closesocket(client);
    }

    bool match_pattern(const std::string& pattern, const std::string& path) {
        if (pattern.find(':') == std::string::npos) return pattern == path;
        // Simple pattern matching for /api/path/:param
        size_t ppos = pattern.find(':');
        return path.substr(0, ppos) == pattern.substr(0, ppos);
    }

    bool serve_file(const std::string& path, Response& res) {
        std::string file_path = base_dir_ + (path == "/" ? "/index.html" : path);
        std::ifstream file(file_path, std::ios::binary);
        if (!file) return false;

        std::ostringstream ss;
        ss << file.rdbuf();

        std::string content_type = "text/html";
        if (path.find(".css") != std::string::npos) content_type = "text/css";
        else if (path.find(".js") != std::string::npos) content_type = "application/javascript";
        else if (path.find(".json") != std::string::npos) content_type = "application/json";
        else if (path.find(".png") != std::string::npos) content_type = "image/png";
        else if (path.find(".ico") != std::string::npos) content_type = "image/x-icon";

        res.set_content(ss.str(), content_type);
        return true;
    }

    void send_response(socket_t client, const Response& res) {
        std::ostringstream ss;
        ss << "HTTP/1.1 " << res.status << " OK\r\n";
        for (auto& [k, v] : res.headers) {
            ss << k << ": " << v << "\r\n";
        }
        ss << "Content-Length: " << res.body.size() << "\r\n";
        ss << "\r\n" << res.body;

        std::string response = ss.str();
        send(client, response.c_str(), (int)response.size(), 0);
    }
};

} // namespace httplib

#endif // CPPHTTPLIB_HTTPLIB_H

