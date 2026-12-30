#pragma once
#include "../ds/CustomString.h"
#include "../ds/DynamicArray.h"
#include "../ds/HashTable.h"
#include "../ds/MinHeap.h"
#include "../ds/Stack.h"
#include "../ds/Graph.h"

#include "../models/Donor.h"
#include "../models/Hospital.h"
#include "../models/BloodRequest.h"
#include "../models/BloodUnit.h"

class BloodBankManager
{
private:
    HashTable<int, Donor> donors;
    HashTable<int, Hospital> hospitals;
    MinHeap<BloodUnit> inventory;
    MinHeap<BloodRequest> requestQueue;
    Graph cityNetwork;
    DynamicArray<int> donorIds;
    DynamicArray<int> hospitalIds;

public:
    BloodBankManager(int numNodes = 10) : cityNetwork(numNodes) {}
    void addDonor(const Donor &d)
    {
        if (!donors.find(d.getId()))
        {
            donorIds.pushBack(d.getId());
        }
        donors.insert(d.getId(), d);
    }
    Donor *findDonor(int id)
    {
        return donors.find(id);
    }
    void addHospital(const Hospital &h)
    {
        if (!hospitals.find(h.getId()))
        {
            hospitalIds.pushBack(h.getId());
        }
        hospitals.insert(h.getId(), h);
    }
    Hospital *findHospital(int id)
    {
        return hospitals.find(id);
    }
    void addBloodUnit(const BloodUnit &unit)
    {
        inventory.push(unit);
    }
    void addBloodRequest(const BloodRequest &req)
    {
        requestQueue.push(req);
    }
    void getShortestPath(int startNode, int targetNode, DynamicArray<int> &path, double &totalDist)
    {
        DynamicArray<double> dist;
        DynamicArray<int> parent;
        cityNetwork.dijkstra(startNode, dist, parent);

        totalDist = dist[targetNode];
        // clear any old path
        path = DynamicArray<int>();

        // Walk backwards from targetNode -> startNode using Stack
        Stack<int> s;
        int curr = targetNode;
        while (curr != -1)
        {
            s.push(curr);
            if (curr == startNode)
                break;
            curr = parent[curr];
        }

        // Pop in forward order: startNode -> ... -> targetNode
        while (!s.isEmpty())
        {
            path.pushBack(s.top());
            s.pop();
        }
    }
    int findNearestHospitalNode(int fromNode, double &bestDist)
    {
        DynamicArray<double> dist;
        DynamicArray<int> parent;
        cityNetwork.dijkstra(fromNode, dist, parent);

        int bestNode = -1;
        bestDist = 1e9;

        for (int i = 0; i < hospitalIds.size(); i++)
        {
            Hospital *h = hospitals.find(hospitalIds[i]);
            if (!h)
                continue;

            int node = h->getNodeIndex();
            if (dist[node] < bestDist)
            {
                bestDist = dist[node];
                bestNode = node;
            }
        }
        return bestNode;
    }
    bool hasPendingRequests() const
    {
        return !requestQueue.isEmpty();
    }
    bool hasInventory() const
    {
        return !inventory.isEmpty();
    }
    BloodRequest processNextRequest()
    {
        if (requestQueue.isEmpty())
        {
            return BloodRequest();
        }
        BloodRequest next = requestQueue.top();
        requestQueue.pop();
        return next;
    }
    BloodUnit getNextExpiringUnit()
    {
        if (inventory.isEmpty())
        {
            return BloodUnit();
        }
        BloodUnit next = inventory.top();
        inventory.pop();
        return next;
    }
    void addRoute(int fromNode, int toNode, double distanceKm)
    {
        cityNetwork.addEdge(fromNode, toNode, distanceKm);
    }
    void findShortestRoute(int startNode, DynamicArray<double> &dist, DynamicArray<int> &parent)
    {
        cityNetwork.dijkstra(startNode, dist, parent);
    }
    const DynamicArray<int> &getDonorIds() const
    {
        return donorIds;
    }
    const DynamicArray<int> &getHospitalIds() const
    {
        return hospitalIds;
    }
};