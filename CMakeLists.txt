# CMakeLists.txt for AtlasDB
cmake_minimum_required(VERSION 3.10)
project(AtlasDB)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MSVC: 源文件为 UTF-8，避免中文注释/字符串在代码页 936 下解析错误
if(MSVC)
  add_compile_options(/utf-8)
endif()

# Include directories (so #include "X.h" finds X in any module)
include_directories(
    include
    include/common
    include/storage
    include/buffer
    include/concurrency
    include/log
    include/executor
    include/index
    include/parser
    include/optimizer
    include/benchmark
)

# Source files
set(SOURCES
    src/buffer/BufferPoolManager.cpp
    src/buffer/Clock.cpp
    src/buffer/Page.cpp
    src/buffer/QueryPlanCache.cpp
    src/storage/DiskManager.cpp
    src/storage/table_heap.cpp
    src/storage/CatalogManager.cpp
    src/index/BPlusTree.cpp
    src/executor/executor.cpp
    src/executor/SeqScanExecutor.cpp
    src/executor/IndexScanExecutor.cpp
    src/executor/InsertExecutor.cpp
    src/executor/JoinExecutor.cpp
    src/executor/AggregationExecutor.cpp
    src/executor/SortExecutor.cpp
    src/concurrency/DeadLockDector.cpp
    src/concurrency/LockManager.cpp
    src/concurrency/Transaction.cpp
    src/concurrency/TransactionManager.cpp
    src/log/LockTable.cpp
    src/log/LogBuffer.cpp
    src/log/WALManager.cpp
    src/log/CheckpointManager.cpp
    src/optimizer/QueryOptimizer.cpp
    src/parser/SQLParser.cpp
    src/benchmark/BenchmarkRunner.cpp
    src/common/config.cpp
)

# Create main library
add_library(minidb ${SOURCES})

# Test executables
add_executable(buffer_pool_test test/buffer_pool_test.cpp)
target_link_libraries(buffer_pool_test minidb)

add_executable(b_plus_tree_test test/b_plus_tree_test.cpp)
target_link_libraries(b_plus_tree_test minidb)

add_executable(executor_test test/executor_test.cpp)
target_link_libraries(executor_test minidb)

add_executable(lock_manager_test test/lock_manager_test.cpp)
target_link_libraries(lock_manager_test minidb)

add_executable(sql_parser_test test/sql_parser_test.cpp)
target_link_libraries(sql_parser_test minidb)

add_executable(integration_test test/integration_test.cpp)
target_link_libraries(integration_test minidb)

# Enable testing
enable_testing()
add_test(NAME buffer_pool_test COMMAND buffer_pool_test)
add_test(NAME b_plus_tree_test COMMAND b_plus_tree_test)
add_test(NAME executor_test COMMAND executor_test)
add_test(NAME lock_manager_test COMMAND lock_manager_test)
add_test(NAME sql_parser_test COMMAND sql_parser_test)
add_test(NAME integration_test COMMAND integration_test)

# Web API 服务（独立可执行文件，不依赖内核库）
set(WEB_SERVER_SOURCES
    web/server/main.cpp
    web/server/HttpServer.cpp
    web/server/ApiHandler.cpp
)
add_executable(atlasdb_server ${WEB_SERVER_SOURCES})
target_include_directories(atlasdb_server PRIVATE ${CMAKE_SOURCE_DIR}/web/server)
if(WIN32)
    target_link_libraries(atlasdb_server PRIVATE minidb ws2_32)
else()
    target_link_libraries(atlasdb_server PRIVATE minidb)
endif()