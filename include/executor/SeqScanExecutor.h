//
//  SeqScanExecutor.h
//  MiniDB
//
//  Created by 张宗煜 on 2026/1/10.
//

#ifndef SEQSCANEXECUTOR_HPP
#define SEQSCANEXECUTOR_HPP

#include "executor.h"
#include "table_heap.h"

class SeqScanExecutor : public Executor {
private:
    TableHeap *table_;
    TableIterator iter_;
    bool initialized_;

public:
    SeqScanExecutor(TableHeap *table);
    ~SeqScanExecutor() override = default;
    void Init() override;
    bool Next(Tuple *tuple, RID *rid) override;
};

#endif
