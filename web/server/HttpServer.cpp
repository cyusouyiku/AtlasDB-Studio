// HttpServer.cpp - HTTP API 层实现（Windows Winsock + 简单 HTTP 解析）
#include "HttpServer.h"
#include "ApiHandler.h"

#include <algorithm>
#include <cstring>
#include <sstream>
#include <thread>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET socket_t;
#define INVALID_SOCKET_VAL ((intptr_t)INVALID_SOCKET)
#define close_socket(s) closesocket((SOCKET)(s))
#else
#include <cerrno>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int socket_t;
#define INVALID_SOCKET_VAL ((intptr_t)-1)
#define close_socket(s) close((int)(s))
#endif

namespace {

const unsigned short DEFAULT_PORT = 8080;
const size_t BUF_SIZE = 65536;

bool parseHttpRequest(const std::string &raw, std::string &method, std::string &path, std::string &body) {
    size_t endHeaders = raw.find("\r\n\r\n");
    if (endHeaders == std::string::npos) return false;
    std::string headers = raw.substr(0, endHeaders);
    body = (endHeaders + 4 <= raw.size()) ? raw.substr(endHeaders + 4) : "";

    size_t line1 = headers.find("\r\n");
    std::string firstLine = (line1 != std::string::npos) ? headers.substr(0, line1) : headers;
    std::istringstream iss(firstLine);
    iss >> method >> path;
    if (method.empty() || path.empty()) return false;

    size_t cl = headers.find("Content-Length:");
    if (cl != std::string::npos) {
        cl += 14;
        while (cl < headers.size() && (headers[cl] == ' ' || headers[cl] == '\t')) ++cl;
        size_t end = cl;
        while (end < headers.size() && headers[end] >= '0' && headers[end] <= '9') ++end;
        if (end > cl) {
            int len = std::stoi(headers.substr(cl, end - cl));
            if (len > 0 && body.size() > (size_t)len) body = body.substr(0, (size_t)len);
        }
    }
    return true;
}

std::string buildResponse(const std::string &json) {
    std::ostringstream out;
    out << "HTTP/1.1 200 OK\r\n";
    out << "Content-Type: application/json; charset=utf-8\r\n";
    out << "Connection: close\r\n";
    out << "Access-Control-Allow-Origin: *\r\n";
    out << "Access-Control-Allow-Methods: POST, GET, OPTIONS\r\n";
    out << "Access-Control-Allow-Headers: Content-Type\r\n";
    out << "Content-Length: " << json.size() << "\r\n\r\n";
    out << json;
    return out.str();
}

void handleClient(intptr_t clientSock, ApiHandler *handler) {
    char buf[BUF_SIZE];
    std::string request;
#ifdef _WIN32
    socket_t s = (SOCKET)clientSock;
#else
    int s = (int)clientSock;
#endif
    for (;;) {
        int n = 0;
#ifdef _WIN32
        n = recv(s, buf, sizeof(buf), 0);
#else
        n = recv(s, buf, sizeof(buf), 0);
#endif
        if (n <= 0) break;
        request.append(buf, n);
        if (request.find("\r\n\r\n") != std::string::npos) {
            size_t cl = request.find("Content-Length:");
            if (cl != std::string::npos) {
                int len = 0;
                sscanf(request.c_str() + cl + 14, "%d", &len);
                size_t bodyStart = request.find("\r\n\r\n") + 4;
                if (request.size() >= bodyStart + (size_t)len) break;
            } else
                break;
        }
        if (request.size() >= sizeof(buf) * 2) break;
    }

    std::string method, path, body;
    std::string json = "{\"error\":\"Bad request\"}";
    if (parseHttpRequest(request, method, path, body)) {
        if (method == "OPTIONS") {
            json = "{}";
        } else if (method == "POST" && (path == "/api/sql" || path == "/api/sql/")) {
            json = handler->executeSql(body);
        } else {
            json = "{\"error\":\"Only POST /api/sql is supported\"}";
        }
    }

    std::string response = buildResponse(json);
#ifdef _WIN32
    send(s, response.data(), (int)response.size(), 0);
    closesocket(s);
#else
    send(s, response.data(), response.size(), 0);
    close(s);
#endif
}

}  // namespace

HttpServer::HttpServer(unsigned short port)
    : port_(port), running_(false), handler_(new ApiHandler()), listen_sock_(INVALID_SOCKET_VAL) {}

HttpServer::~HttpServer() {
    stop();
    delete handler_;
    handler_ = nullptr;
}

void HttpServer::start() {
    if (running_) return;
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return;
#endif
    socket_t s;
#ifdef _WIN32
    s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) return;
#else
    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return;
#endif
    int opt = 1;
#ifdef _WIN32
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));
#else
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif
    struct sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port_);
    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        close_socket(s);
        return;
    }
    if (listen(s, 5) != 0) {
        close_socket(s);
        return;
    }
    listen_sock_ = (intptr_t)s;
    running_ = true;
    server_thread_ = std::thread(&HttpServer::runLoop, this);
}

void HttpServer::runLoop() {
    while (running_ && listen_sock_ != INVALID_SOCKET_VAL) {
        struct sockaddr_in clientAddr;
        socklen_t len = sizeof(clientAddr);
#ifdef _WIN32
        socket_t client = accept((SOCKET)listen_sock_, (struct sockaddr *)&clientAddr, (int *)&len);
        if (client == INVALID_SOCKET) break;
#else
        int client = accept((int)listen_sock_, (struct sockaddr *)&clientAddr, &len);
        if (client < 0) break;
#endif
        handleClient((intptr_t)client, handler_);
    }
#ifdef _WIN32
    WSACleanup();
#endif
}

void HttpServer::stop() {
    running_ = false;
    if (listen_sock_ != INVALID_SOCKET_VAL) {
        close_socket(listen_sock_);
        listen_sock_ = INVALID_SOCKET_VAL;
    }
    if (server_thread_.joinable())
        server_thread_.join();
#ifdef _WIN32
    WSACleanup();
#endif
}

std::string HttpServer::handleRequest(const std::string &request) {
    if (!running_ || handler_ == nullptr) {
        return "{\"error\":\"server not running\"}";
    }
    return handler_->executeSql(request);
}
