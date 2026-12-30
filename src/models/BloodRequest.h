#pragma once
#include "../ds/CustomString.h"

class BloodRequest
{
private:
    int requestId;
    int hospitalId;
    CustomString bloodGroup;
    int quantity;
    int urgency;
    CustomString timestamp;

public:
    BloodRequest()
    {
        requestId = 0;
        hospitalId = 0;
        bloodGroup = "";
        quantity = 0;
        urgency = 0;
        timestamp = "";
    }
    BloodRequest(int rid, int hid, int q, int u, const CustomString &b, const CustomString &t)
    {
        requestId = rid;
        hospitalId = hid;
        quantity = q;
        urgency = u;
        bloodGroup = b;
        timestamp = t;
    }

    bool isValid() const
    {
        return requestId > 0 && hospitalId > 0 && quantity > 0 && bloodGroup.length() > 0;
    }
    int getRequestId() const
    {
        return requestId;
    }
    int getHospitalId() const
    {
        return hospitalId;
    }
    int getQuantity() const
    {
        return quantity;
    }
    int getUrgency() const
    {
        return urgency;
    }
    CustomString getBloodGroup() const
    {
        return bloodGroup;
    }
    CustomString getTimestamp() const
    {
        return timestamp;
    }
    bool operator<(const BloodRequest &other) const
    {
        if (urgency != other.urgency)
            return urgency < other.urgency;
        return timestamp < other.timestamp;
    }
    bool operator>(const BloodRequest &other) const
    {
        if (urgency != other.urgency)
            return urgency > other.urgency;
        return timestamp > other.timestamp;
    }
};