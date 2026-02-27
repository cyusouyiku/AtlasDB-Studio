//
//  SeqScanExecutor.cpp
//  MiniDB
//
//  Created by 张宗煜 on 2026/1/10.
//

#include "SeqScanExecutor.h"
#include "../storage/table_heap.h"
#include "../common/types.h"

SeqScanExecutor::SeqScanExecutor(TableHeap *table) 
    : table_(table), iter_(table->Begin()), initialized_(true) {
}

void SeqScanExecutor::Init() {
    iter_ = table_->Begin();
    initialized_ = true;  // 若构造时已 Begin() 则此处冗余，保持接口一致
}

bool SeqScanExecutor::Next(Tuple *tuple, RID *rid) {
    if (!initialized_) {
        Init();
    }
    
    if (iter_ == table_->End()) {
        return false;
    }
    
    *tuple = *iter_;
    if (rid != nullptr) {
        *rid = iter_.GetRID();
    }
    ++iter_;
    return true;
}
