// This file was created with the help of AI by me for accurate storage and loading of the data.

#pragma once
#include <cstdio>
#include <cstdlib>
#include "../ds/CustomString.h"
#include "../ds/DynamicArray.h"
#include "../models/Donor.h"
#include "../models/Hospital.h"
#include "../models/BloodUnit.h"
#include "../models/BloodRequest.h"
#include "BloodBankManager.h"

class FileStorage
{
private:
    static void splitCSV(const char *line, DynamicArray<CustomString> &out)
    {
        char token[256];
        int t = 0;

        for (int i = 0;; i++)
        {
            char c = line[i];

            if (c == ',' || c == '\n' || c == '\r' || c == '\0')
            {
                token[t] = '\0';
                out.pushBack(CustomString(token));
                t = 0;

                if (c == '\0' || c == '\n' || c == '\r')
                {
                    break;
                }
            }
            else
            {
                if (t < 255)
                {
                    token[t++] = c;
                }
            }
        }
    }

public:
    // ---------------- DONORS ----------------
    static bool saveDonors(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "w");
        if (!file)
            return false;

        const DynamicArray<int> &ids = manager.getDonorIds();
        for (int i = 0; i < ids.size(); i++)
        {
            Donor *d = manager.findDonor(ids[i]);
            if (!d)
                continue;

            fprintf(file, "%d,%s,%s,%s,%s,%s,%d\n",
                    d->getId(),
                    d->getName().c_str(),
                    d->getBloodGroup().c_str(),
                    d->getPhone().c_str(),
                    d->getCity().c_str(),
                    d->getLastDonationDate().c_str(),
                    d->getNodeIndex());
        }

        fclose(file);
        return true;
    }

    static bool loadDonors(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "r");
        if (!file)
            return false;

        char line[512];
        while (fgets(line, sizeof(line), file))
        {
            DynamicArray<CustomString> cols;
            splitCSV(line, cols);

            if (cols.size() < 7)
                continue;

            int id = atoi(cols[0].c_str());
            int nodeIndex = atoi(cols[6].c_str());

            Donor d(id, cols[1], cols[2], cols[3], cols[4], cols[5], nodeIndex);
            if (d.isValid())
            {
                manager.addDonor(d);
            }
        }

        fclose(file);
        return true;
    }

    // ---------------- HOSPITALS ----------------
    static bool saveHospitals(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "w");
        if (!file)
            return false;

        const DynamicArray<int> &ids = manager.getHospitalIds();
        for (int i = 0; i < ids.size(); i++)
        {
            Hospital *h = manager.findHospital(ids[i]);
            if (!h)
                continue;

            fprintf(file, "%d,%s,%s,%s,%d\n",
                    h->getId(),
                    h->getName().c_str(),
                    h->getPhone().c_str(),
                    h->getCity().c_str(),
                    h->getNodeIndex());
        }

        fclose(file);
        return true;
    }

    static bool loadHospitals(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "r");
        if (!file)
            return false;

        char line[512];
        while (fgets(line, sizeof(line), file))
        {
            DynamicArray<CustomString> cols;
            splitCSV(line, cols);

            if (cols.size() < 5)
                continue;

            int id = atoi(cols[0].c_str());
            int nodeIndex = atoi(cols[4].c_str());

            Hospital h(id, cols[1], cols[2], cols[3], nodeIndex);
            if (h.isValid())
            {
                manager.addHospital(h);
            }
        }

        fclose(file);
        return true;
    }

    // ---------------- BLOOD INVENTORY ----------------
    static bool saveInventory(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "w");
        if (!file)
            return false;

        DynamicArray<BloodUnit> temp;
        while (manager.hasInventory())
        {
            BloodUnit u = manager.getNextExpiringUnit();
            fprintf(file, "%d,%d,%d,%s,%s\n",
                    u.getUnitId(),
                    u.getDonorId(),
                    u.getHospitalId(),
                    u.getBloodGroup().c_str(),
                    u.getExpiryDate().c_str());
            temp.pushBack(u);
        }

        // Restore units back into the MinHeap
        for (int i = 0; i < temp.size(); i++)
        {
            manager.addBloodUnit(temp[i]);
        }

        fclose(file);
        return true;
    }

    static bool loadInventory(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "r");
        if (!file)
            return false;

        char line[512];
        while (fgets(line, sizeof(line), file))
        {
            DynamicArray<CustomString> cols;
            splitCSV(line, cols);

            if (cols.size() < 5)
                continue;

            int unitId = atoi(cols[0].c_str());
            int donorId = atoi(cols[1].c_str());
            int hospitalId = atoi(cols[2].c_str());

            BloodUnit u(unitId, donorId, hospitalId, cols[3], cols[4]);
            if (u.isValid())
            {
                manager.addBloodUnit(u);
            }
        }

        fclose(file);
        return true;
    }

    // ---------------- BLOOD REQUESTS ----------------
    static bool saveRequests(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "w");
        if (!file)
            return false;

        DynamicArray<BloodRequest> temp;
        while (manager.hasPendingRequests())
        {
            BloodRequest r = manager.processNextRequest();
            fprintf(file, "%d,%d,%d,%d,%s,%s\n",
                    r.getRequestId(),
                    r.getHospitalId(),
                    r.getQuantity(),
                    r.getUrgency(),
                    r.getBloodGroup().c_str(),
                    r.getTimestamp().c_str());
            temp.pushBack(r);
        }

        // Restore requests back into the MinHeap
        for (int i = 0; i < temp.size(); i++)
        {
            manager.addBloodRequest(temp[i]);
        }

        fclose(file);
        return true;
    }

    static bool loadRequests(const char *path, BloodBankManager &manager)
    {
        FILE *file = fopen(path, "r");
        if (!file)
            return false;

        char line[512];
        while (fgets(line, sizeof(line), file))
        {
            DynamicArray<CustomString> cols;
            splitCSV(line, cols);

            if (cols.size() < 6)
                continue;

            int requestId = atoi(cols[0].c_str());
            int hospitalId = atoi(cols[1].c_str());
            int quantity = atoi(cols[2].c_str());
            int urgency = atoi(cols[3].c_str());

            BloodRequest r(requestId, hospitalId, quantity, urgency, cols[4], cols[5]);
            if (r.isValid())
            {
                manager.addBloodRequest(r);
            }
        }

        fclose(file);
        return true;
    }

    // ---------------- CONVENIENCE SAVE / LOAD ALL ----------------
    static bool saveAll(BloodBankManager &manager)
    {
        bool ok = true;
        ok = saveDonors("data/donors.csv", manager) && ok;
        ok = saveHospitals("data/hospitals.csv", manager) && ok;
        ok = saveInventory("data/inventory.csv", manager) && ok;
        ok = saveRequests("data/requests.csv", manager) && ok;
        return ok;
    }

    static bool loadAll(BloodBankManager &manager)
    {
        bool ok = true;
        ok = loadDonors("data/donors.csv", manager) && ok;
        ok = loadHospitals("data/hospitals.csv", manager) && ok;
        ok = loadInventory("data/inventory.csv", manager) && ok;
        ok = loadRequests("data/requests.csv", manager) && ok;
        return ok;
    }
};