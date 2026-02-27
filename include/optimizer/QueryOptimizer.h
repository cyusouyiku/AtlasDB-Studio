//
//  QueryOptimizer.h
//  MiniDB
//
//  Created by Framework Generator on 2026/1/24.
//

#ifndef QUERYOPTIMIZER_H
#define QUERYOPTIMIZER_H

#include <string>

// 查询优化器（规划中）
class QueryOptimizer {
public:
    QueryOptimizer();
    ~QueryOptimizer();

    std::string OptimizeQuery(const std::string& query);
};

#endif // QUERYOPTIMIZER_H