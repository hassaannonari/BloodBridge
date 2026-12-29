#pragma once
#include "DynamicArray.h"

template <typename T>
class MinHeap{
    private:
    DynamicArray<T> heap;
    void swapElements(T& i, T& j){
        T temp = i;
        i = j;
        j = temp;
    }
    int parent(int i){
        return (i-1)/2;
    }
    int leftChild(int i){
        return (i*2+1);
    }
    int rightChild(int i){
        return (i*2+2);
    }
    void siftUp(int index){
        while(index>0){
            int p = parent(index);
            if(heap[index]<heap[p]){
                swapElements(heap[p], heap[index]);
                index = p;
            }else{
                break;
            }
        }
    }
    void siftDown(int index){
        int n = heap.size();
        while(true){
            int smallest = index;
            int left = leftChild(index);
            int right = rightChild(index);
            if(left < n && heap[left] < heap[smallest]){
                smallest = left;
            }
             if(right < n && heap[right] < heap[smallest]){
                smallest = right;
            }
             if(smallest != index){
                swapElements(heap[smallest], heap[index]);
                index = smallest;
            }else{
                break;
            }
        }
    }

    public:
    void push(const T& val){
        heap.pushBack(val);
        siftUp(heap.size()-1);
    }
    void pop(){
        if(heap.isEmpty()){
            return;
        }
        heap[0] = heap[heap.size() - 1];
        heap.popBack();
        if(!heap.isEmpty()){
            siftDown(0);
        }
    }
    T& top(){
        return heap[0];
    }
    const T& top()const{
        return heap[0];
    }
    bool isEmpty() const{
        return heap.isEmpty();
    }
    int size() const{
        return heap.size();
    }
    void clear(){
        heap.clear();
    }

};
