cmake_minimum_required(VERSION 3.14)
project(TradePro VERSION 2.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Common source files
set(COMMON_SOURCES
    src/User.cpp
    src/Portfolio.cpp
    src/Market.cpp
    src/Transaction.cpp
    src/TradingEngine.cpp
    src/Utils.cpp
)

# Header files
set(HEADERS
    include/User.h
    include/Portfolio.h
    include/Market.h
    include/Transaction.h
    include/TradingEngine.h
    include/Utils.h
    include/httplib.h
    include/json.h
    include/ApiServer.h
)

# Web Server executable (Main)
add_executable(TradePro
    src/main_web.cpp
    src/ApiServer.cpp
    ${COMMON_SOURCES}
    ${HEADERS}
)

# Console executable (Optional)
add_executable(TradePro_Console
    src/main.cpp
    ${COMMON_SOURCES}
    ${HEADERS}
)

# Include directories
target_include_directories(TradePro PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(TradePro_Console PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Platform-specific settings
if(WIN32)
    # Link Windows libraries
    target_link_libraries(TradePro PRIVATE winhttp ws2_32)
    target_link_libraries(TradePro_Console PRIVATE winhttp)

    # Enable Unicode support
    target_compile_definitions(TradePro PRIVATE UNICODE _UNICODE)
    target_compile_definitions(TradePro_Console PRIVATE UNICODE _UNICODE)
else()
    # For Linux/macOS, use libcurl
    find_package(CURL REQUIRED)
    target_link_libraries(TradePro PRIVATE CURL::libcurl pthread)
    target_link_libraries(TradePro_Console PRIVATE CURL::libcurl)
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(TradePro PRIVATE /W4)
    target_compile_options(TradePro_Console PRIVATE /W4)
else()
    target_compile_options(TradePro PRIVATE -Wall -Wextra)
    target_compile_options(TradePro_Console PRIVATE -Wall -Wextra)
endif()

# Copy web files and data directory
add_custom_command(TARGET TradePro POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:TradePro>/data"
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:TradePro>/web"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/web" "$<TARGET_FILE_DIR:TradePro>/web"
)

add_custom_command(TARGET TradePro_Console POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:TradePro_Console>/data"
)

# Installation
install(TARGETS TradePro TradePro_Console
    RUNTIME DESTINATION bin
)

message(STATUS "")
message(STATUS "╔════════════════════════════════════════════╗")
message(STATUS "║  TradePro - Professional Trading Platform  ║")
message(STATUS "╠════════════════════════════════════════════╣")
message(STATUS "║  Version: ${PROJECT_VERSION}                            ║")
message(STATUS "║  C++ Standard: ${CMAKE_CXX_STANDARD}                          ║")
message(STATUS "╚════════════════════════════════════════════╝")
message(STATUS "")

