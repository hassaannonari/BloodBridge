#include <iostream>
#include <cassert>

#include "../src/ds/CustomString.h"
#include "../src/ds/DynamicArray.h"
#include "../src/ds/LinkedList.h"
#include "../src/ds/Stack.h"
#include "../src/ds/Queue.h"
#include "../src/ds/HashTable.h"
#include "../src/ds/MinHeap.h"
#include "../src/ds/Graph.h"

void testCustomString() {
    CustomString s = "Hey This is String";
    CustomString s2 = "Hey this is str2 \n";
    CustomString numInt = "42";
    CustomString numDbl = "4.56";

    assert(s.length() == 18);
    assert(s.toLower() == CustomString("hey this is string"));
    assert(numInt.toInt() == 42);
    assert(numDbl.toDouble() == 4.56);

    s2 = s2.trim();
    assert(s2.length() == 16);
    assert(!(s == s2));
    assert(s < s2);   // 'T' (84) < 't' (116)
    assert(s2 > s);

    std::cout << "Pass: CustomString\n";
}

void testDynamicArray() {
    DynamicArray<int> arr;
    for (int i = 0; i < 20; i++) {
        arr.pushBack(i * 10);
    }
    assert(arr.size() == 20);
    assert(arr[0] == 0);
    assert(arr[19] == 190);

    arr.popBack();
    assert(arr.size() == 19);

    // Deep copy check
    DynamicArray<int> copyArr = arr;
    copyArr[0] = 999;
    assert(arr[0] == 0);
    assert(copyArr[0] == 999);

    arr.clear();
    assert(arr.size() == 0);

    std::cout << "Pass: DynamicArray\n";
}

void testLinkedList() {
    LinkedList<int> list;
    list.pushBack(20);
    list.pushFront(10);
    list.pushBack(30);
    list.pushBack(40);

    assert(list.find(10) != nullptr);
    assert(list.find(30) != nullptr);
    assert(list.find(99) == nullptr);

    list.remove(10); // head
    list.remove(30); // middle
    list.remove(40); // tail
    list.remove(99); // non-existent

    assert(list.find(10) == nullptr);
    assert(list.find(20) != nullptr);
    assert(list.find(30) == nullptr);
    assert(list.find(40) == nullptr);

    list.popFront();
    assert(list.isEmpty());

    std::cout << "Pass: LinkedList\n";
}

void testStack() {
    Stack<int> st;
    assert(st.isEmpty());

    st.push(10);
    st.push(20);
    st.push(30);

    assert(st.top() == 30); st.pop();
    assert(st.top() == 20); st.pop();
    assert(st.top() == 10); st.pop();
    assert(st.isEmpty());

    std::cout << "[PASS] Stack\n";
}

void testQueue() {
    Queue<int> q;
    assert(q.isEmpty());

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    assert(q.front() == 10); q.dequeue();
    assert(q.front() == 20); q.dequeue();
    assert(q.front() == 30); q.dequeue();
    assert(q.isEmpty());

    std::cout << "[PASS] Queue\n";
}

void testHashTable() {
    HashTable<int, CustomString> donors;
    donors.insert(101, CustomString("Ali"));
    donors.insert(102, CustomString("Sara"));

    assert(donors.contains(101));
    assert(*donors.find(101) == CustomString("Ali"));
    assert(donors.find(999) == nullptr);

    donors.remove(101);
    assert(!donors.contains(101));

    HashTable<CustomString, int> hospitals;
    hospitals.insert(CustomString("Mayo"), 0);
    hospitals.insert(CustomString("Jinnah"), 1);

    assert(hospitals.contains(CustomString("Mayo")));
    assert(*hospitals.find(CustomString("Jinnah")) == 1);

    std::cout << "[PASS] HashTable\n";
}

void testMinHeap() {
    MinHeap<int> heap;
    heap.push(40);
    heap.push(10);
    heap.push(30);
    heap.push(5);
    heap.push(20);

    assert(heap.top() == 5);  heap.pop();
    assert(heap.top() == 10); heap.pop();
    assert(heap.top() == 20); heap.pop();
    assert(heap.top() == 30); heap.pop();
    assert(heap.top() == 40); heap.pop();
    assert(heap.isEmpty());

    std::cout << "[PASS] MinHeap\n";
}

void testGraph() {
    Graph g(4);
    g.addEdge(0, 1, 2.0);
    g.addEdge(0, 2, 5.0);
    g.addEdge(1, 2, 1.0);
    g.addEdge(1, 3, 4.0);
    g.addEdge(2, 3, 1.0);

    DynamicArray<int> order;
    g.bfs(0, order);
    assert(order.size() == 4);
    assert(order[0] == 0);

    DynamicArray<double> dist;
    DynamicArray<int> parent;
    g.dijkstra(0, dist, parent);

    assert(dist[0] == 0.0);
    assert(dist[1] == 2.0);
    assert(dist[2] == 3.0);
    assert(dist[3] == 4.0); 
    assert(parent[3] == 2);
    assert(parent[2] == 1);
    assert(parent[1] == 0);

    std::cout << "Pass: Graph (BFS + Dijkstra)\n";
}

int main() {
    testCustomString();
    testDynamicArray();
    testLinkedList();
    testStack();
    testQueue();
    testHashTable();
    testMinHeap();
    testGraph();

    std::cout << "\nAll 8 zero-STL data structure tests passed!\n";
    return 0;
}