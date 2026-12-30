#include <cassert>
#include <iostream>
#include <cstdlib>
#include "../src/core/BloodBankManager.h"
#include "../src/core/FileStorage.h"

void testSaveAndLoadAll() {
    // Ensure data/ directory exists (Linux/Kali)
    system("mkdir -p data");

    // 1. Populate original manager
    BloodBankManager writer(5);

    writer.addDonor(Donor(1, "Ali Khan", "O+", "0300-1111111", "Lahore", "2026-08-01", 0));
    writer.addDonor(Donor(2, "Sara Ahmed", "A-", "0300-2222222", "Okara", "2026-09-15", 1));

    writer.addHospital(Hospital(101, "Mayo Hospital", "042-1111111", "Lahore", 2));
    writer.addHospital(Hospital(102, "DHQ Hospital", "044-2222222", "Okara", 4));

    writer.addBloodUnit(BloodUnit(1, 1, 101, "O+", "2027-03-01"));
    writer.addBloodUnit(BloodUnit(2, 2, 102, "A-", "2026-12-31"));
    writer.addBloodUnit(BloodUnit(3, 1, 101, "B+", "2027-01-15"));

    writer.addBloodRequest(BloodRequest(10, 101, 2, 3, "O+", "2026-12-30 10:00"));
    writer.addBloodRequest(BloodRequest(11, 102, 1, 1, "A-", "2026-12-30 12:00"));
    writer.addBloodRequest(BloodRequest(12, 101, 3, 1, "B+", "2026-12-30 09:00"));

    // 2. Save everything to data/*.csv
    assert(FileStorage::saveAll(writer));

    // Verify writer's heaps were NOT destroyed during save
    assert(writer.hasInventory());
    assert(writer.hasPendingRequests());

    // 3. Load into a completely fresh manager
    BloodBankManager reader(5);
    assert(FileStorage::loadAll(reader));

    // Verify Donors
    assert(reader.getDonorIds().size() == 2);
    Donor* d1 = reader.findDonor(1);
    assert(d1 != nullptr);
    assert(d1->getName() == "Ali Khan");
    assert(d1->getBloodGroup() == "O+");
    assert(d1->getPhone() == "0300-1111111");
    assert(d1->getCity() == "Lahore");
    assert(d1->getLastDonationDate() == "2026-08-01");
    assert(d1->getNodeIndex() == 0);

    // Verify Hospitals
    assert(reader.getHospitalIds().size() == 2);
    Hospital* h2 = reader.findHospital(102);
    assert(h2 != nullptr);
    assert(h2->getName() == "DHQ Hospital");
    assert(h2->getCity() == "Okara");
    assert(h2->getNodeIndex() == 4);

    // Verify Inventory MinHeap order after reload
    assert(reader.hasInventory());
    assert(reader.getNextExpiringUnit().getUnitId() == 2); // 2026-12-31
    assert(reader.getNextExpiringUnit().getUnitId() == 3); // 2027-01-15
    assert(reader.getNextExpiringUnit().getUnitId() == 1); // 2027-03-01
    assert(!reader.hasInventory());

    // Verify Requests MinHeap order & tie-breaker after reload
    assert(reader.hasPendingRequests());
    assert(reader.processNextRequest().getRequestId() == 12); // urg 1, 09:00
    assert(reader.processNextRequest().getRequestId() == 11); // urg 1, 12:00
    assert(reader.processNextRequest().getRequestId() == 10); // urg 3, 10:00
    assert(!reader.hasPendingRequests());

    std::cout << "Pass: FileStorage CSV Save & Load Round-Trip\n";
}

int main() {
    testSaveAndLoadAll();
    std::cout << "\nAll FileStorage tests passed!\n";
    return 0;
}