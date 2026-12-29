#pragma once
#include "CustomString.h"
#include "LinkedList.h"

template<typename K, typename V>
class Entry{
    public:
    K key;
    V value;
    Entry(){}
    Entry(const K& k, const V& v){
        key = k;
        value = v;
    }
    bool operator==(const Entry& other)const{
        return key == other.key;
    }

};

template<typename K, typename V>
class HashTable{
    private:
    LinkedList<Entry<K,V>>* buckets;
    int TableSize, count;
    int computeHash(int key) const{
        int h = key%TableSize;
        if(h<0){
            h+=TableSize;
        }
        return h;
    }
    int computeHash(const CustomString& key)const{
       const char* ch = key.c_str();
       unsigned long h = 0;
       for(int i = 0; ch[i]!='\0'; i++){
        h = (h*31 + static_cast<unsigned char>(ch[i]))%TableSize;
       }
       return static_cast<int>(h);
    }
    int hash(const K& key)const{
        return computeHash(key);
    }

    public:
    HashTable(int size = 101){
        TableSize = size;
        count = 0;
        buckets = new LinkedList<Entry<K, V>>[TableSize];
    }

    void insert(const K& key, const V& value){
        int index = hash(key);
        Node<Entry<K, V>>* curr = buckets[index].getHead();
        while(curr!=nullptr){
            if(curr->data.key == key){
                curr->data.value = value;
                return;
            }
            curr = curr->next;
        }
        buckets[index].pushBack(Entry<K,V>(key,value));
        count++;
    }
    V* find(const K& key){
        int index = hash(key);
        Node<Entry<K,V>>* curr = buckets[index].getHead();
        while(curr!=nullptr){
            if(curr->data.key == key){
                return &(curr->data.value);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    const V* find(const K& key)const{
        int index = hash(key);
        Node<Entry<K,V>>* curr = buckets[index].getHead();
        while(curr!=nullptr){
            if(curr->data.key == key){
                return &(curr->data.value);
            }
            curr=curr->next;
        }
        return nullptr;
    }

    bool remove(const K& key){
        int index = hash(key);
        bool deleted = buckets[index].remove(Entry<K, V>(key, V()));
        if(deleted){
            count--;
        }
        return deleted;
    }
    bool contains(const K& key) const{
        return find(key)!=nullptr;
    }
    void clear(){
        for (int i = 0; i < TableSize; i++)
        {
            buckets[i].clear();
            count = 0;
        }
        
    }

    //Getter functions
    int size() const{
        return count;
    }
    bool isEmpty() const{
        return count==0;
    }
    int getTableSize() const{
        return TableSize;
    }
    ~HashTable(){
        delete[] buckets;
    }
};
