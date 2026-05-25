// Stock Market Trading Platform - Web Server Entry Point
#include "ApiServer.h"
#include <iostream>
#include <csignal>

ApiServer* serverPtr = nullptr;

void signalHandler(int signal) {
    std::cout << "\nShutting down server...\n";
    if (serverPtr) {
        // Server will be cleaned up
    }
    exit(0);
}

int main(int argc, char* argv[]) {
    int port = 8080;
    
    // Parse command line arguments
    if (argc > 1) {
        try {
            port = std::stoi(argv[1]);
        } catch (...) {
            std::cout << "Usage: " << argv[0] << " [port]\n";
            std::cout << "Default port: 8080\n";
            return 1;
        }
    }

    // Set up signal handler
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    std::cout << R"(
  ╔═══════════════════════════════════════════════════════════════╗
  ║                                                               ║
  ║     ████████╗██████╗  █████╗ ██████╗ ███████╗                 ║
  ║     ╚══██╔══╝██╔══██╗██╔══██╗██╔══██╗██╔════╝                 ║
  ║        ██║   ██████╔╝███████║██║  ██║█████╗                   ║
  ║        ██║   ██╔══██╗██╔══██║██║  ██║██╔══╝                   ║
  ║        ██║   ██║  ██║██║  ██║██████╔╝███████╗                 ║
  ║        ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝╚═════╝ ╚══════╝                 ║
  ║                         PRO                                   ║
  ║           Professional Trading Platform                       ║
  ║                                                               ║
  ║   Features:                                                   ║
  ║   • Real-time Crypto Prices (Binance API)                     ║
  ║   • Simulated Stock Trading                                   ║
  ║   • Portfolio Management                                      ║
  ║   • Transaction History                                       ║
  ║                                                               ║
  ╚═══════════════════════════════════════════════════════════════╝
)" << std::endl;

    try {
        ApiServer server;
        serverPtr = &server;
        server.run(port);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

