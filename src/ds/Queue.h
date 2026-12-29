#pragma once
#include "LinkedList.h"

template<typename T>

class Queue{
    private:
    LinkedList<T> list;

    public:
    void enqueue(const T& val){
        list.pushBack(val);
    }
    void dequeue(){
        if(!list.isEmpty()){
        list.popFront();
        }
    }
    T& front(){
        return list.getHead()->data;
    }
    const T& front()const{
        return list.getHead()->data;
    }
    bool isEmpty() const{
        return list.isEmpty();
    }
    int size() const{
        return list.size();
    }
    void clear(){
        list.clear();
    }
};