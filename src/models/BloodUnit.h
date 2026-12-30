#pragma once
#include "../ds/CustomString.h"

class BloodUnit
{
private:
    int unitId;
    CustomString bloodGroup;
    int donorId;
    int hospitalId;
    CustomString expiryDate;

public:
    BloodUnit(){
        unitId = 0;
        donorId = 0;
        hospitalId = 0;
        bloodGroup = "";
        expiryDate = "";
    }
    BloodUnit(int ui, int di, int hi, const CustomString& b, const CustomString& e){
        unitId = ui;
        donorId = di;
        hospitalId = hi;
        bloodGroup = b;
        expiryDate = e;
    }

    bool isValid() const{
        return unitId > 0 && bloodGroup.length() > 0 && expiryDate.length() > 0;
    } 

    int getUnitId()const{
        return unitId;
    }
    int getDonorId()const{
        return donorId;
    }
    int getHospitalId()const{
        return hospitalId;
    }
    CustomString getBloodGroup()const{
        return bloodGroup;
    }
    CustomString getExpiryDate()const{
        return expiryDate;
    }

    bool operator<(const BloodUnit& other)const{
        return this->expiryDate<other.expiryDate;
    }
    bool operator>(const BloodUnit& other)const{
        return this->expiryDate>other.expiryDate;
    }
};