#pragma once
#include "LinkedList.h"

template <typename T>



class Stack{
    private:
    LinkedList<T> list;
    public:
    void push( const T& val){
        list.pushFront(val);
    }
    void pop(){
        if(!list.isEmpty()){
            list.popFront();
        }
    }
    T& top(){
        return list.getHead()->data;
    }
     const T& top()const{
        return list.getHead()->data;
    }
    bool isEmpty()const{
        return list.isEmpty();
    }
    int size()const{
        return list.size();
    }
    void clear(){
        list.clear();
    }
};

