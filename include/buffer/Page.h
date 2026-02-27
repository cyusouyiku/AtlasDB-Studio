//
//  Page.h
//  MiniDB
//
//  Created by 张宗煜 on 2026/1/3.
//
#ifndef PAGE_H
#define PAGE_H

#include <mutex>
#include "../common/config.h"

class Page {
public:
    char data[PAGE_SIZE];  // 页面数据，使用char数组以字节为单位存储
    int page_id;
    bool is_dirty;
    int pin_count;
    std::mutex latch;

public:
    Page();
    ~Page();

    void Reset();

    const char *GetData() const;
    char *GetData();

    int GetPageId() const;
    void SetPageId(int page_id);

    int GetPinCount() const;
    void Pin();
    void Unpin();

    bool IsDirty() const;
    void SetDirty(bool is_dirty);

    void Lock();
    void Unlock();
};

#endif
