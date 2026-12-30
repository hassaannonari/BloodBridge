#pragma once
#include "../ds/CustomString.h"

class Hospital{
    private:
    int id;
    CustomString name;
    CustomString phone;
    CustomString city;
    int nodeIndex;

    public:
    Hospital(){
        id = 0;
        nodeIndex = -1;
        name = "";
        phone = "";
        city = "";
    }

    Hospital(int i, const CustomString& n, const CustomString& p, const CustomString& c, int ind){
        id = i;
        name = n;
        phone = p;
        city = c;
        nodeIndex = ind;
    }
    bool isValid() const{
        return id > 0 && name.length() > 0;
    } 
    int getId()const{
        return id;
    }
    CustomString getName()const{
        return name;
    }
    CustomString getPhone()const{
        return phone;
    }
    CustomString getCity()const{
        return city;
    }
    int getNodeIndex()const{
        return nodeIndex;
    }
};
