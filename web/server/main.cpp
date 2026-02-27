// AtlasDB API 服务入口：监听 8080，提供 POST /api/sql。
#include "HttpServer.h"
#include <iostream>
#include <csignal>

static HttpServer *g_server = nullptr;

extern "C" void onSignal(int) {
    if (g_server) g_server->stop();
}

int main() {
    HttpServer server(8080);
    g_server = &server;
#ifdef _WIN32
    (void)onSignal;
#else
    std::signal(SIGINT, onSignal);
#endif
    std::cout << "AtlasDB API: http://localhost:8080  (POST /api/sql)\nPress Enter to stop.\n";
    server.start();
    std::cin.get();
    std::cout << "Stopping...\n";
    server.stop();
    g_server = nullptr;
    std::cout << "Bye.\n";
    return 0;
}
