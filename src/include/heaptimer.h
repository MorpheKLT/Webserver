#ifndef HEAP_TIMER_H
#define HEAP_TIMER_H

#include <vector>
#include <unordered_map>  //faster than <map> for search, using Hash Table(like dictionary in Python)
#include <functional>     //function<void()>
#include <chrono>         //clock
#include <assert.h>       //for debugging

using namespace std;

typedef function<void()> TimeoutCallBack;      //function for expired timer
typedef chrono::high_resolution_clock Clock;
typedef chrono::milliseconds MS;
typedef Clock::time_point TimeStamp;           //type of time point

struct TimerNode{
    int id;
    TimeStamp expires;
    TimeoutCallBack cb;
    bool operator<(const TimerNode &tn){       //heap_[i] < heap_[j] equivalent to heap_[i].expires < heap_[j].expires
        return expires < tn.expires;
    }
};

class HeapTimer{
private:
    vector<TimerNode> heap_;            //use vector + unordered_map to realize min Heap
    unordered_map<int, size_t> ref_;
    void siftup_(size_t index_i);
    bool siftdown_(size_t index, size_t index_end);
    void swapnode_(size_t index_i, size_t index_j);
    void delnode_(size_t index_i);
public:
    HeapTimer(){ heap_.reserve(64); }    //reserve vector size
    ~HeapTimer(){ clear(); }

    void update(int id, int ExpireTime);
    void add(int id, int ExpireTime, const TimeoutCallBack& cb);
    void work(int id);                  //call the node's cbFunction and delete the node
    void clear();                       //clear all elements
    void tick();
    void pop();
    int GetNextTick();
};

#endif