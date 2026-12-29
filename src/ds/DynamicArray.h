#pragma once

template<typename T>

class DynamicArray{
    private:
    T* data;
    int capacity, count;
    public:
    DynamicArray(){
        count = 0;
        capacity = 4;
        data = new T[capacity];
    }
    DynamicArray(const DynamicArray& other){
        capacity = other.capacity;
        count = other.count;
        data = new T[capacity];
        for (int i = 0; i < count; i++)
        {
            data[i] = other.data[i];
        }
    }
    DynamicArray& operator=(const DynamicArray& other){
            if(this==&other){
                return *this;
            }
             delete[] data;
             capacity = other.capacity;
            count = other.count;
        data = new T[capacity];
            
            for (int i = 0; i < count; i++)
        {
            data[i] = other.data[i];
        }
        return *this;
    }
    T& operator[](int index){
            return data[index];
    }
   const T& operator[](int index)const{
            return data[index];
        
    }
    void resize(int newCap){
        capacity = newCap;
        T* newData = new T[newCap];
        for(int i = 0; i<count; i++){
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
    void pushBack(const T& val){
        if(count==capacity){
            resize(capacity*2);
        }
        data[count++] = val;
    }
    void popBack(){
        if(count>0){
            count--;
        }
    }
    int size()const{
        return count;
    }
    int getCapacity()const{
        return capacity;
    }
    bool isEmpty()const{
        return count==0;
    }
    void clear(){
        count = 0;
    }
    ~DynamicArray(){
        delete[] data;
    }

};