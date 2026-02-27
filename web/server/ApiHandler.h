// ApiHandler.h - API 请求处理
#ifndef APIHANDLER_HPP
#define APIHANDLER_HPP

#include <string>

// ApiHandler 负责将 HTTP 层传下来的请求解析为业务请求，
// 并调用数据库内核相关组件执行，再将结果序列化为字符串返回。
class ApiHandler {
public:
    ApiHandler();
    ~ApiHandler();

    // 统一入口：根据请求内容路由到不同类型的处理函数，返回序列化后的响应。
    std::string handleRequest(const std::string &request);

    // 执行 SQL，返回前端可直接使用的 JSON：{"columns":[...],"rows":[...]} 或 {"error":"..."}
    std::string executeSql(const std::string &sql);

private:
    // 解析请求类型与负载，例如：
    // "SQL:select * from t" -> category="sql", payload="select * from t"
    // "TX:begin"            -> category="tx",  payload="begin"
    // 其它                  -> category="other"
    void parseRequest(const std::string &request,
                      std::string &category,
                      std::string &payload);

    // 处理 SQL 相关请求（查询、插入等），返回 JSON 或其它格式的字符串响应。
    std::string handleSqlRequest(const std::string &payload);

    // 处理事务相关请求（BEGIN/COMMIT/ROLLBACK 等）。
    std::string handleTransactionRequest(const std::string &payload);

    // 处理其它管理类或元数据类请求（如表列表、健康检查等）。
    std::string handleOtherRequest(const std::string &payload);
};

#endif  // APIHANDLER_HPP