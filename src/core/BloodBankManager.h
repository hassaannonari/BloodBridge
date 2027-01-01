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
        if (!h.isValid() ||
            h.getNodeIndex() < 0 ||
            h.getNodeIndex() >= cityNetwork.getNumVertices())
        {
            return;
        }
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
    bool hasPendingRequests() const
    {
        return !requestQueue.isEmpty();
    }
    bool hasInventory() const
    {
        return !inventory.isEmpty();
    }
    void getInventoryUnits(DynamicArray<BloodUnit> &out) const
    {
        out = DynamicArray<BloodUnit>();
        DynamicArray<BloodUnit> sorted;
        MinHeap<BloodUnit> copy = inventory;
        while (!copy.isEmpty())
        {
            BloodUnit unit = copy.top();
            copy.pop();
            sorted.pushBack(unit);
        }
        for (int i = 0; i < sorted.size(); i++)
        {
            out.pushBack(sorted[i]);
        }
    }
    void getPendingRequests(DynamicArray<BloodRequest> &out) const
    {
        out = DynamicArray<BloodRequest>();
        MinHeap<BloodRequest> copy = requestQueue;
        while (!copy.isEmpty())
        {
            BloodRequest request = copy.top();
            copy.pop();
            out.pushBack(request);
        }
    }
    int countInventoryForGroup(const CustomString &bloodGroup) const
    {
        int count = 0;
        DynamicArray<BloodUnit> units;
        getInventoryUnits(units);
        for (int i = 0; i < units.size(); i++)
        {
            if (units[i].getBloodGroup() == bloodGroup)
            {
                count++;
            }
        }
        return count;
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
    void addRoad(int u, int v, double w) {
    cityNetwork.addEdge(u, v, w); // undirected or directed, matching your Graph::addEdge
    }
    void addRoute(int u, int v, double w)
    {
        addRoad(u, v, w);
    }
    int getCityNodeCount() const
    {
        return cityNetwork.getNumVertices();
    }
    void findShortestRoute(int startNode, DynamicArray<double> &dist, DynamicArray<int> &parent)
    {
        cityNetwork.dijkstra(startNode, dist, parent);
    }
    // ==================== LIVE MAP & DISPATCH HELPERS ====================

    // Reconstructs forward shortest path (startNode -> ... -> targetNode) using Stack
    void getShortestPath(int startNode, int targetNode, DynamicArray<int> &path, double &totalDist)
    {
        DynamicArray<double> dist;
        DynamicArray<int> parent;
        cityNetwork.dijkstra(startNode, dist, parent);

        totalDist = dist[targetNode];
        path = DynamicArray<int>(); // reset

        Stack<int> s;
        int curr = targetNode;
        while (curr != -1)
        {
            s.push(curr);
            if (curr == startNode)
                break;
            curr = parent[curr];
        }

        while (!s.isEmpty())
        {
            path.pushBack(s.top());
            s.pop();
        }
    }

    // Finds nearest hospital node to an accident scene
    int findNearestHospitalNode(int fromNode, double &bestDist)
    {
        DynamicArray<double> dist;
        DynamicArray<int> parent;
        cityNetwork.dijkstra(fromNode, dist, parent);

        int bestNode = -1;
        bestDist = 1e9;

        for (int i = 0; i < hospitalIds.size(); i++)
        {
            const Hospital *h = hospitals.find(hospitalIds[i]);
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
    int findHospitalIdAtNode(int nodeIndex) const
    {
        for (int i = 0; i < hospitalIds.size(); i++)
        {
            const Hospital *h = hospitals.find(hospitalIds[i]);
            if (h && h->getNodeIndex() == nodeIndex)
            {
                return h->getId();
            }
        }
        return 0;
    }

    // Finds nearest compatible donor home node
    int findNearestDonorNode(int fromNode, const CustomString &bloodGroup, double &bestDist)
    {
        DynamicArray<double> dist;
        DynamicArray<int> parent;
        cityNetwork.dijkstra(fromNode, dist, parent);

        int bestNode = -1;
        bestDist = 1e9;

        for (int i = 0; i < donorIds.size(); i++)
        {
            Donor *d = donors.find(donorIds[i]);
            if (!d || !(d->getBloodGroup() == bloodGroup))
                continue;

            int node = d->getNodeIndex();
            if (dist[node] < bestDist)
            {
                bestDist = dist[node];
                bestNode = node;
            }
        }
        return bestNode;
    }

    // Pops the soonest-to-expire blood unit matching a specific blood group
    BloodUnit dispatchMatchingUnit(const CustomString &neededGroup)
    {
        DynamicArray<BloodUnit> skipped;
        BloodUnit matched;

        while (!inventory.isEmpty())
        {
            BloodUnit u = inventory.top();
            inventory.pop();

            if (u.getBloodGroup() == neededGroup)
            {
                matched = u;
                break;
            }
            skipped.pushBack(u);
        }

        for (int i = 0; i < skipped.size(); i++)
        {
            inventory.push(skipped[i]);
        }
        return matched;
    }
    bool dispatchRequest(const BloodRequest &request, DynamicArray<BloodUnit> &dispatched)
    {
        dispatched = DynamicArray<BloodUnit>();

        if (!request.isValid())
        {
            return false;
        }

        int available = countInventoryForGroup(request.getBloodGroup());
        if (available < request.getQuantity())
        {
            return false;
        }

        DynamicArray<BloodUnit> retained;
        int dispatchedCount = 0;

        while (!inventory.isEmpty())
        {
            BloodUnit unit = inventory.top();
            inventory.pop();

            if (unit.getBloodGroup() == request.getBloodGroup() &&
                dispatchedCount < request.getQuantity())
            {
                dispatched.pushBack(unit);
                dispatchedCount++;
            }
            else
            {
                retained.pushBack(unit);
            }
        }

        for (int i = 0; i < retained.size(); i++)
        {
            inventory.push(retained[i]);
        }

        return dispatchedCount == request.getQuantity();
    }
    bool processNextRequestWithDispatch(DynamicArray<BloodUnit> &dispatched)
    {
        dispatched = DynamicArray<BloodUnit>();
        if (requestQueue.isEmpty())
        {
            return false;
        }

        BloodRequest request = requestQueue.top();
        if (!dispatchRequest(request, dispatched))
        {
            return false;
        }

        requestQueue.pop();
        return true;
    }

    bool updateDonor(const Donor &updated)
    {
        Donor *existing = donors.find(updated.getId());
        if (!existing || !updated.isValid())
            return false;
        *existing = updated;
        return true;
    }

    bool deleteDonor(int donorId)
    {
        if (!donors.remove(donorId))
            return false;

        DynamicArray<int> nextIds;
        for (int i = 0; i < donorIds.size(); i++)
        {
            if (donorIds[i] != donorId)
                nextIds.pushBack(donorIds[i]);
        }
        donorIds = nextIds;
        return true;
    }

    bool updateHospital(const Hospital &updated)
    {
        Hospital *existing = hospitals.find(updated.getId());
        if (!existing || !updated.isValid() ||
            updated.getNodeIndex() < 0 ||
            updated.getNodeIndex() >= cityNetwork.getNumVertices())
            return false;
        *existing = updated;
        return true;
    }

    bool deleteHospital(int hospitalId)
    {
        if (!hospitals.remove(hospitalId))
            return false;

        DynamicArray<int> nextIds;
        for (int i = 0; i < hospitalIds.size(); i++)
        {
            if (hospitalIds[i] != hospitalId)
                nextIds.pushBack(hospitalIds[i]);
        }
        hospitalIds = nextIds;
        return true;
    }

    void mergeDonors(Donor *arr, int l, int mid, int r)
    {
        int n = r - l + 1;
        Donor *temp = new Donor[n];

        int i = l, j = mid + 1, k = 0;
        while (i <= mid && j <= r)
        {
            if (arr[i].getId() <= arr[j].getId())
            {
                temp[k++] = arr[i++];
            }
            else
            {
                temp[k++] = arr[j++];
            }
        }
        while (i <= mid)
            temp[k++] = arr[i++];
        while (j <= r)
            temp[k++] = arr[j++];

        for (int p = 0; p < n; p++)
        {
            arr[l + p] = temp[p];
        }
        delete[] temp;
    }

    void mergeSortDonors(Donor *arr, int l, int r)
    {
        if (l >= r)
            return;
        int mid = l + (r - l) / 2;
        mergeSortDonors(arr, l, mid);
        mergeSortDonors(arr, mid + 1, r);
        mergeDonors(arr, l, mid, r);
    }

    // Returns a sorted DynamicArray of all donors
    void getDonorsSortedById(DynamicArray<Donor> &out)
    {
        int count = donorIds.size();
        out = DynamicArray<Donor>();
        if (count == 0)
            return;

        Donor *arr = new Donor[count];
        int idx = 0;
        for (int i = 0; i < count; i++)
        {
            Donor *d = donors.find(donorIds[i]);
            if (d)
                arr[idx++] = *d;
        }

        if (idx > 1)
        {
            mergeSortDonors(arr, 0, idx - 1);
        }

        for (int i = 0; i < idx; i++)
        {
            out.pushBack(arr[i]);
        }
        delete[] arr;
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