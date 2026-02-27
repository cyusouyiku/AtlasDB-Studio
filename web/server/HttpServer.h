// HttpServer.h - HTTP API 层
#ifndef HTTPSERVER_HPP
#define HTTPSERVER_HPP

#include <cstdint>
#include <string>
#include <thread>

class ApiHandler;

// 对外提供 HTTP 服务的入口：监听端口，解析 POST /api/sql，调用 ApiHandler 执行 SQL，返回 JSON。
class HttpServer {
public:
    explicit HttpServer(unsigned short port = 8080);
    ~HttpServer();

    // 阻塞式启动：监听 port，循环处理请求，直到 stop() 被调用或程序退出。
    void start();
    void stop();

    // 单次请求处理（供测试或内联调用）。
    std::string handleRequest(const std::string &request);

private:
    unsigned short port_;
    bool running_;
    ApiHandler *handler_;
    intptr_t listen_sock_;
    std::thread server_thread_;

    void runLoop();

    HttpServer(const HttpServer &) = delete;
    HttpServer &operator=(const HttpServer &) = delete;
};

#endif  // HTTPSERVER_HPP