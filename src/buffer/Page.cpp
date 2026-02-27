//
//  Page.cpp
//  MiniDB
//
//  Created by 张宗煜 on 2026/1/3.
//

#include "Page.h"
#include <mutex>
#include <cstring>

Page::Page() : data{}, page_id(-1), is_dirty(false), pin_count(0) {
}

Page::~Page() {

}

void Page::Reset() {
    this->page_id = -1;
    this->is_dirty = false;
    this->pin_count = 0;
}

const char* Page::GetData() const {
    return this->data;
}

char* Page::GetData() {
    return this->data;
}

int Page::GetPageId() const {
    return this->page_id;
}

void Page::SetPageId(int page_id){
    this->page_id = page_id;
}

int Page::GetPinCount() const{
    return this->pin_count;
}
void Page::Pin(){
    this->pin_count++;
}
void Page::Unpin(){
    if (this->pin_count > 0) {
        this->pin_count--;
    }
}
bool Page::IsDirty() const{
    return this->is_dirty;
}
void Page::SetDirty(bool is_dirty){
    this->is_dirty = is_dirty;
}
void Page::Lock() {
    this->latch.lock();
}
void Page::Unlock() {
    this->latch.unlock();
}
