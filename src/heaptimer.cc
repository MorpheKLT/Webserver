#include "./include/heaptimer.h"

void HeapTimer::siftup_(size_t index_i){
    assert(index_i < heap_.size()); //size_t won't be negative
    size_t index_j = (index_i-1)/2; //parent node, truncate towards zero(positive integer towards floor)
    while(index_j > 0){
        if (heap_[index_j] < heap_[index_i]) break; //until parent node smaller, actually, should be <=
        swapnode_(index_i, index_j);
        index_i = index_j;                          //sift up further
        index_j = (index_i-1)/2;
    }
}

bool HeapTimer::siftdown_(size_t index, size_t index_end){
    assert(index <= heap_.size() && index_end <= heap_.size());
    size_t index_i = index;
    size_t index_j = index_i*2 + 1; //left-child node
    while(index_j < index_end){     //inside the vector size(or limited size)
        if (index_j+1<index_end && heap_[index_j+1]<heap_[index_j]) index_j++;  //if right-child node also exists, choose the smaller child
        if (heap_[index_i] < heap_[index_j]) break;
        swapnode_(index_i, index_j);
        index_i = index_j;          //sift down further
        index_j = index_i*2 + 1;
    }
    return index_i > index;
}

void HeapTimer::swapnode_(size_t index_i, size_t index_j){
    assert(index_i < heap_.size() && index_j < heap_.size());
    swap(heap_[index_i], heap_[index_j]);   //swap two elements in vector, content of heap_[index_i] changed!
    //use new id to redirect its index
    ref_[heap_[index_i].id] = index_i;
    ref_[heap_[index_j].id] = index_j;
}

void HeapTimer::delnode_(size_t index_i){
    assert(!heap_.empty() && index_i < heap_.size());
    size_t index_last = heap_.size()-1; //index of last element, equivalent to the new heap size after delete
    if(index_i < index_last){           //exchange the target node to the last element
        swapnode_(index_i, index_last);
        if(!siftdown_(index_i, index_last)){
            siftup_(index_i);
        }
    }
    //erase the last element
    ref_.erase(heap_.back().id);
    heap_.pop_back();
}

void HeapTimer::update(int id, int ExpireTime){
    assert(!heap_.empty() && ref_.count(id)>0);
    size_t index = ref_[id];
    heap_[index].expires = Clock::now()+MS(ExpireTime);
    if (!siftdown_(index, heap_.size())){
        siftup_(index);
    }
}

void HeapTimer::add(int id, int ExpireTime, const TimeoutCallBack& cb){
    assert(id >= 0); //only for debug, if "assert" annoucement fails, it will terminate the program
    size_t index;
    if (ref_.count(id) == 0){   //new node
        index = heap_.size();   //index is the end(size) of the vector
        ref_[id] = index;       //use id to search index in vector
        heap_.push_back( {id, Clock::now()+MS(ExpireTime), cb} ); //append new node to the vector
        siftup_(index);
    }
    else{   //node id already exists
        index = ref_[id];       //search its index in vector
        heap_[index].expires = Clock::now()+MS(ExpireTime); //update the new ExpireTime(expires)
        heap_[index].cb = cb;
        if (!siftdown_(index, heap_.size())){
            siftup_(index);
        }
    }
}

void HeapTimer::work(int id){
    if (heap_.empty() || ref_.count(id) == 0) return;

    size_t index = ref_[id];
    TimerNode node = heap_[index];
    node.cb();
    delnode_(index);
}

void HeapTimer::clear(){    //clear all elements
    heap_.clear();
    ref_.clear();
}

void HeapTimer::tick(){
    while(!heap_.empty()){
        TimerNode node = heap_.front(); //top node(smallest)
        if (chrono::duration_cast<MS>(node.expires - Clock::now()).count() > 0) break; //not expired yet!
        //top node already expired:
        node.cb();
        pop();
    }
}

void HeapTimer::pop(){
    delnode_(0);
}

int HeapTimer::GetNextTick(){   //get the rest time of next not expired node
    tick();             //process potentially already expired node
    size_t res = -1;    //initialize with the maximum value(size_t: only positive integer)
    if (!heap_.empty()){
        res = chrono::duration_cast<MS>(heap_.front().expires-Clock::now()).count();
        if (res < 0) res = 0;
    }
    return res;
}