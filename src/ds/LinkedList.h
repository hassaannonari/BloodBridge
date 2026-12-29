#pragma once
template <typename T>

class Node{
    public:
     T data;
    Node<T>* next;
    Node<T>* prev;

    Node(const T& val){
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

template <typename T>
class LinkedList{
    private:
    Node<T>* head;
    Node<T>* tail;
    int count;

    public:
    LinkedList(){
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

   

    void pushFront(const T& val){
        Node<T>* newNode = new Node<T>(val);
        count++;
        if(head == nullptr){
            head = newNode;
            tail = newNode;
            return;
        }
        head->prev = newNode;
        newNode->next = head;
        head = newNode;
        return;
    }
    void pushBack(const T& val){
        Node<T>* newNode = new Node<T>(val);
        count++;
        if(head == nullptr){
            head = newNode;
            tail = newNode;
            return;
        }
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
        return;
    }

    void popFront(){
        if(head == nullptr){
            return;
        }
        Node<T>* rptr = head;
        head = head->next;
        if(head){
        head->prev = nullptr;
        }
        if(head==nullptr){
            tail = nullptr;
        }
        delete rptr;
        count--;
        return;
    }
    bool remove(const T& val){
        Node<T>* rptr = head;
        while(rptr!=nullptr){
            if(rptr->data == val){
                break;
            }
            rptr = rptr->next;
        }
        if(rptr==nullptr){
            return false;
        }
        if(rptr->prev!=nullptr){
        rptr->prev->next = rptr->next;
        }else{
            head = rptr->next;
        }
        if(rptr->next!=nullptr){
        rptr->next->prev = rptr->prev;
        }else{
           tail = rptr->prev;
        }
    
        delete rptr;
        count--;
        return true;
    }

    Node<T>* find(const T& val) const{
        Node<T>* rptr = head;
        while(rptr!=nullptr){
            if(rptr->data ==val){
                return rptr;
            }
            rptr = rptr->next;
        }
            return rptr;
    }

    void clear(){
        if(head == nullptr){
            return;
        }
        Node<T>* rptr = head;
        while(rptr!=nullptr){
            Node<T>* bptr = rptr;
            rptr = rptr->next;
            delete bptr;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    int size()const{
        return count;
    }
    bool isEmpty()const{
        return count==0;
    }
    Node<T>* getHead() const{
        return head;
    }
    Node<T>* getTail() const{
        return  tail;
    }
     ~LinkedList(){
        clear();
    }
};