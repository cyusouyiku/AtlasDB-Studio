// ApiHandler.cpp - API 请求处理实现
#include "ApiHandler.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

#include "buffer/BufferPoolManager.h"
#include "common/types.h"
#include "parser/SQLParser.h"
#include "storage/DiskManager.h"
#include "storage/table_heap.h"

namespace {

// 去掉字符串前后的空白字符。
std::string trim(const std::string &s) {
    std::string result = s;
    auto not_space = [](unsigned char ch) { return !std::isspace(ch); };

    result.erase(result.begin(),
                 std::find_if(result.begin(), result.end(), not_space));
    result.erase(std::find_if(result.rbegin(), result.rend(), not_space).base(),
                 result.end());
    return result;
}

// 一个非常简单的内核上下文：仅管理 users 表的 TableHeap。
struct KernelContext {
    DiskManager *disk{nullptr};
    BufferPoolManager *bpm{nullptr};
    TableHeap *users{nullptr};

    KernelContext() = default;

    void Init() {
        if (disk != nullptr) return;
        disk = new DiskManager("integration_test.db");
        bpm = new BufferPoolManager(64, disk);
        users = new TableHeap(bpm);

        // 如果表是空的，插入几条示例数据。这里完全通过内核接口写入。
        Tuple dummy;
        int count = 0;
        for (auto it = users->Begin(); it != users->End(); ++it) {
            (void)*it;
            ++count;
        }
        if (count == 0) {
            for (int i = 1; i <= 3; ++i) {
                Tuple t;
                t.SetSize(sizeof(int));
                t.SetIntValue(0, i);  // 仅存 id
                RID rid;
                users->InsertTuple(t, &rid);
            }
        }
    }

    ~KernelContext() {
        delete users;
        delete bpm;
        delete disk;
    }
};

KernelContext &GetKernel() {
    static KernelContext ctx;
    ctx.Init();
    return ctx;
}

}  // namespace

ApiHandler::ApiHandler() = default;

ApiHandler::~ApiHandler() = default;

std::string ApiHandler::handleRequest(const std::string &request) {
    std::string category;
    std::string payload;
    parseRequest(request, category, payload);

    if (category == "sql") {
        return handleSqlRequest(payload);
    }
    if (category == "tx") {
        return handleTransactionRequest(payload);
    }
    return handleOtherRequest(payload);
}

void ApiHandler::parseRequest(const std::string &request,
                              std::string &category,
                              std::string &payload) {
    std::string trimmed = trim(request);

    // 非严格协议：仅基于前缀进行简单分类，便于后续扩展为完整的 HTTP/JSON 协议。
    const std::string sql_prefix1 = "SQL:";
    const std::string sql_prefix2 = "SQL ";
    const std::string tx_prefix1 = "TX:";
    const std::string tx_prefix2 = "TX ";

    if (trimmed.rfind(sql_prefix1, 0) == 0) {
        category = "sql";
        payload = trim(trimmed.substr(sql_prefix1.size()));
    } else if (trimmed.rfind(sql_prefix2, 0) == 0) {
        category = "sql";
        payload = trim(trimmed.substr(sql_prefix2.size()));
    } else if (trimmed.rfind(tx_prefix1, 0) == 0) {
        category = "tx";
        payload = trim(trimmed.substr(tx_prefix1.size()));
    } else if (trimmed.rfind(tx_prefix2, 0) == 0) {
        category = "tx";
        payload = trim(trimmed.substr(tx_prefix2.size()));
    } else {
        category = "other";
        payload = trimmed;
    }
}

std::string ApiHandler::handleSqlRequest(const std::string &payload) {
    return executeSql(payload);
}

// 使用 SQLParser + TableHeap 执行一个极简版 SELECT * FROM users 查询。
// 以及 INSERT INTO users (...) VALUES (...)
// 返回 {"columns":[...],"rows":[...]} 或 {"error":"..."}。
std::string ApiHandler::executeSql(const std::string &payload) {
    std::string sql = trim(payload);
    if (sql.empty()) {
        return "{\"error\":\"empty sql\"}";
    }

    SQLParser parser;
    ParseResult pr = parser.ParseQuery(sql);
    if (!pr.success) {
        std::ostringstream oss;
        oss << "{\"error\":\"parse error: " << pr.error_message << "\"}";
        return oss.str();
    }

    KernelContext &ctx = GetKernel();
    if (ctx.users == nullptr) {
        return "{\"error\":\"kernel not initialized\"}";
    }

    auto it = pr.attributes.find("table");
    if (it == pr.attributes.end()) {
        return "{\"error\":\"statement missing table name\"}";
    }
    std::string table = it->second;
    // 目前仅支持 users 表（忽略大小写）。
    std::string table_lower;
    table_lower.reserve(table.size());
    std::transform(table.begin(), table.end(), std::back_inserter(table_lower),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (table_lower != "users") {
        std::ostringstream oss;
        oss << "{\"error\":\"only table 'users' is supported currently\"}";
        return oss.str();
    }

    if (pr.type == SQLStatementType::SELECT) {
        std::vector<int> ids;
        for (auto it2 = ctx.users->Begin(); it2 != ctx.users->End(); ++it2) {
            Tuple t = *it2;
            if (t.GetSize() >= sizeof(int)) {
                int id = t.GetIntValue(0);
                ids.push_back(id);
            }
        }

        std::ostringstream json;
        json << "{\"columns\":[\"id\",\"name\",\"created_at\"],\"rows\":[";
        for (size_t i = 0; i < ids.size(); ++i) {
            if (i > 0) json << ",";
            int id = ids[i];
            json << "{\"id\":" << id
                 << ",\"name\":\"User" << id
                 << "\",\"created_at\":\"2026-02-27\"}";
        }
        json << "]}";
        return json.str();
    }

    if (pr.type == SQLStatementType::INSERT) {
        auto vit = pr.attributes.find("values");
        if (vit == pr.attributes.end()) {
            return "{\"error\":\"INSERT missing values\"}";
        }
        std::string values_str = vit->second;
        // 目前仅支持单值 INSERT INTO users VALUES (id) 或 INSERT INTO users(id) VALUES (id)
        std::string first;
        std::stringstream ss(values_str);
        std::getline(ss, first, ',');
        first = trim(first);
        if (!first.empty() && (first.front() == '\'' || first.front() == '\"')) {
            first.erase(first.begin());
        }
        if (!first.empty() && (first.back() == '\'' || first.back() == '\"')) {
            first.pop_back();
        }
        int id = 0;
        try {
            id = std::stoi(first);
        } catch (...) {
            return "{\"error\":\"INSERT only supports integer id value currently\"}";
        }

        Tuple t;
        t.SetSize(sizeof(int));
        t.SetIntValue(0, id);
        RID rid;
        if (!ctx.users->InsertTuple(t, &rid)) {
            return "{\"error\":\"InsertTuple failed\"}";
        }

        return "{\"columns\":[\"affected_rows\"],\"rows\":[{\"affected_rows\":1}]}";
    }

    return "{\"error\":\"only SELECT and INSERT are supported in current API\"}";
}

std::string ApiHandler::handleTransactionRequest(const std::string &payload) {
    // 这里后续可以调用 TransactionManager 等组件。
    return std::string(
               "{\"status\":\"ok\",\"type\":\"tx\",\"action\":\"") +
           payload + "\"}";
}

std::string ApiHandler::handleOtherRequest(const std::string &payload) {
    // 这里可以根据 payload 决定是获取表列表、健康检查等。
    return std::string("{\"status\":\"ok\",\"type\":\"other\",\"payload\":\"") +
           payload + "\"}";
}