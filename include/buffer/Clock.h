//
//  Clock.h
//  MiniDB
//
//  Created by 张宗煜 on 2026/1/4.
//

#ifndef CLOCK_HPP
#define CLOCK_HPP

#include <vector>
#include <mutex>
#include <cstddef>

class Clock {
private:
    size_t frame;
    std::vector<bool> use_bits;
    std::vector<bool> in_replacer;
    int clock_hand;
    std::mutex latch;

public:
    explicit Clock(size_t frame);
    ~Clock();
    bool Victim(int& frame_id);
    void Pin(int frame_id);
    void Unpin(int frame_id);
    size_t Size();
};

#endif
