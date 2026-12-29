#pragma once
#include "LinkedList.h"
#include "DynamicArray.h"
#include "MinHeap.h"
#include "Queue.h"

class Edge{
    public:
    int to;
    double weight;
    Edge(){}
    Edge(int t, double w){
        to = t;
        weight = w;
    }

};

class PQNode{
     public:
    int vertex;
    double dist;
    PQNode(){}
    PQNode(int v, double d){
        vertex = v;
        dist = d;
    }
    bool operator<(const PQNode& other) const{
        return this->dist<other.dist;
    }

};
class Graph{
    private:
    int numVertices;
    DynamicArray<LinkedList<Edge>> adjList;
    public:
    Graph(int v = 0){
        numVertices = v;
        for (int i = 0; i < numVertices; i++)
        {
            LinkedList<Edge> l;
            adjList.pushBack(l);
        }
        
    }
    void addVertex(){
        LinkedList<Edge> l;
        adjList.pushBack(l);
        numVertices++;
    }
    void addEdge(int u, int v, double weight, bool undirected = true){
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices){
            return;
        } 
        adjList[u].pushBack(Edge(v, weight));
        if(undirected){
            adjList[v].pushBack(Edge(u, weight));
        }
    }
    void bfs(int start, DynamicArray<int>& order) const{
        if (start < 0 || start >= numVertices){
            return;
        }

        DynamicArray<bool> visited;
        for (int i = 0; i < numVertices; i++) {
         visited.pushBack(false);
}
        visited[start] = true;
        Queue<int> q;
        q.enqueue(start);
        while(!q.isEmpty()){
            int u = q.front();
            q.dequeue();
            order.pushBack(u);
            Node<Edge>* curr = adjList[u].getHead();
            while(curr!=nullptr){
                int v = curr->data.to;
                if(!visited[v]){
                    visited[v] = true;
                    q.enqueue(v);
                }
            curr = curr->next;

            }
        }

        
        
        
    }
    void dijkstra(int start, DynamicArray<double>& dist, DynamicArray<int>& parent) const{
        dist.clear();
        parent.clear();
        const double temp = 1e18;
        for (int i = 0; i < numVertices; i++)
        {
            dist.pushBack(temp);
            parent.pushBack(-1);
        }
        if (start < 0 || start >= numVertices){
            return;
        }
        dist[start] = 0.0;
        MinHeap<PQNode> pq;
        pq.push(PQNode(start, 0.0));
        while(!pq.isEmpty()){
            PQNode node = pq.top();
            pq.pop();
            int u = node.vertex;
            if (node.dist > dist[u]) {
            continue;
        }
        Node<Edge>* curr = adjList[u].getHead();
        while(curr!=nullptr){
            int v = curr->data.to;
            double w = curr->data.weight;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push(PQNode(v, dist[v]));
            }
            curr = curr->next;
        }
    }
}

    int getNumVertices() const{
        return numVertices;
    }
    const LinkedList<Edge>& getNeighbors(int u) const{
        return adjList[u];
    }
    
};