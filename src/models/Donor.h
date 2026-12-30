#pragma once
#include "../ds/CustomString.h"

class Donor{
    private:
    int id;
    CustomString name;
    CustomString bloodGroup;
    CustomString phone;
    CustomString city;
    CustomString lastDonationDate;
    int nodeIndex;

    public:
    Donor(){
        id = 0;
        nodeIndex = -1;
        name = "";
        bloodGroup = "";
        phone = "";
        city = "";
        lastDonationDate = "";
    }

    Donor(int i, const CustomString& n, const CustomString& b, const CustomString& p, const CustomString& c, const CustomString& ld, int ind){
        id = i;
        name = n;
        bloodGroup = b;
        phone = p;
        city = c;
        lastDonationDate = ld;
        nodeIndex = ind;
    }
    bool isValid() const{
        return id > 0 && name.length() > 0 && bloodGroup.length() > 0;
    } 
    int getId()const{
        return id;
    }
    CustomString getName()const{
        return name;
    }
    CustomString getBloodGroup()const{
        return bloodGroup;
    }
    CustomString getPhone()const{
        return phone;
    }
    CustomString getCity()const{
        return city;
    }
    CustomString getLastDonationDate()const{
        return lastDonationDate;
    }
    int getNodeIndex()const{
        return nodeIndex;
    }
};
