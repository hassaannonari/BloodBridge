#include <cassert>
#include <iostream>
#include "../src/core/BloodBankManager.h"

void testDonorsAndHospitals()
{
    BloodBankManager manager(5);

    Donor d1(1, "Ali Khan", "O+", "0300-1111111", "Lahore", "2026-08-01", 0);
    Donor d2(2, "Sara Ahmed", "A-", "0300-2222222", "Okara", "2026-09-15", 1);

    manager.addDonor(d1);
    manager.addDonor(d2);

    // Verify lookup
    Donor *foundD1 = manager.findDonor(1);
    assert(foundD1 != nullptr);
    assert(foundD1->getName() == "Ali Khan");
    assert(foundD1->getBloodGroup() == "O+");
    assert(manager.findDonor(999) == nullptr);

    // Verify duplicate ID does not duplicate in donorIds
    Donor d1Updated(1, "Ali Khan", "O+", "0300-9999999", "Lahore", "2026-10-01", 0);
    manager.addDonor(d1Updated);
    assert(manager.getDonorIds().size() == 2);
    assert(manager.findDonor(1)->getPhone() == "0300-9999999");

    Hospital h1(101, "Mayo Hospital", "042-1111111", "Lahore", 2);
    Hospital h2(102, "DHQ Hospital", "044-2222222", "Okara", 4);

    manager.addHospital(h1);
    manager.addHospital(h2);

    assert(manager.findHospital(101) != nullptr);
    assert(manager.findHospital(101)->getName() == "Mayo Hospital");
    assert(manager.findHospital(999) == nullptr);

    // Verify hospital deduplication
    manager.addHospital(h1);
    assert(manager.getHospitalIds().size() == 2);

    std::cout << "Pass: Donors & Hospitals\n";
}

void testInventoryOrdering()
{
    BloodBankManager manager(5);
    assert(!manager.hasInventory());

    // Add out of order by expiry date
    BloodUnit u1(1, 1, 101, "O+", "2027-03-01");
    BloodUnit u2(2, 2, 102, "A-", "2026-12-31");
    BloodUnit u3(3, 1, 101, "B+", "2027-01-15");

    manager.addBloodUnit(u1);
    manager.addBloodUnit(u2);
    manager.addBloodUnit(u3);

    assert(manager.hasInventory());

    // Soonest expiry must come out first
    assert(manager.getNextExpiringUnit().getUnitId() == 2);
    assert(manager.getNextExpiringUnit().getUnitId() == 3);
    assert(manager.getNextExpiringUnit().getUnitId() == 1);

    assert(!manager.hasInventory());

    // Empty-heap guard check
    BloodUnit emptyUnit = manager.getNextExpiringUnit();
    assert(!emptyUnit.isValid());

    std::cout << "Pass: Inventory Expiry Ordering\n";
}

void testRequestPriority()
{
    BloodBankManager manager(5);
    assert(!manager.hasPendingRequests());

    // Urgency: 1 = Critical, 2 = Urgent, 3 = Normal (tie-break by timestamp)
    BloodRequest r1(10, 101, 2, 3, "O+", "2026-12-30 10:00");
    BloodRequest r2(11, 102, 1, 1, "A-", "2026-12-30 12:00");
    BloodRequest r3(12, 101, 3, 1, "B+", "2026-12-30 09:00");
    BloodRequest r4(13, 102, 1, 2, "O-", "2026-12-30 11:00");

    manager.addBloodRequest(r1);
    manager.addBloodRequest(r2);
    manager.addBloodRequest(r3);
    manager.addBloodRequest(r4);

    assert(manager.hasPendingRequests());

    // Expected order: r3 (urg 1, 09:00), r2 (urg 1, 12:00), r4 (urg 2), r1 (urg 3)
    assert(manager.processNextRequest().getRequestId() == 12);
    assert(manager.processNextRequest().getRequestId() == 11);
    assert(manager.processNextRequest().getRequestId() == 13);
    assert(manager.processNextRequest().getRequestId() == 10);

    assert(!manager.hasPendingRequests());

    // Empty-heap guard check
    BloodRequest emptyReq = manager.processNextRequest();
    assert(!emptyReq.isValid());

    std::cout << "Pass Request Priority & Tie-Breaking\n";
}

void testColdChainRouting()
{
    BloodBankManager manager(5);

    // Build graph where indirect route (0->1->2->3 = 7km) beats direct (0->3 = 15km)
    manager.addRoute(0, 1, 2.0);
    manager.addRoute(1, 2, 3.0);
    manager.addRoute(2, 3, 2.0);
    manager.addRoute(0, 3, 15.0);
    manager.addRoute(3, 4, 4.0);

    DynamicArray<double> dist;
    DynamicArray<int> parent;
    manager.findShortestRoute(0, dist, parent);

    assert(dist[0] == 0.0);
    assert(dist[1] == 2.0);
    assert(dist[2] == 5.0);
    assert(dist[3] == 7.0);
    assert(dist[4] == 11.0);

    std::cout << "Pass: Cold-Chain Dijkstra Routing\n";
}

void testRequestDispatchUpdatesInventory()
{
    BloodBankManager manager(5);
    manager.addBloodUnit(BloodUnit(1, 1, 101, "O+", "2027-03-01"));
    manager.addBloodUnit(BloodUnit(2, 1, 101, "O+", "2026-12-31"));
    manager.addBloodUnit(BloodUnit(3, 1, 101, "A+", "2027-01-15"));

    BloodRequest request(20, 101, 2, 1, "O+", "2026-12-30 10:00");
    manager.addBloodRequest(request);

    DynamicArray<BloodUnit> dispatched;
    assert(manager.processNextRequestWithDispatch(dispatched));
    assert(dispatched.size() == 2);
    assert(dispatched[0].getExpiryDate() == "2026-12-31");
    assert(manager.countInventoryForGroup("O+") == 0);
    assert(manager.countInventoryForGroup("A+") == 1);

    std::cout << "Pass: Request Dispatch Updates Inventory\n";
}

int main()
{
    testDonorsAndHospitals();
    testInventoryOrdering();
    testRequestPriority();
    testColdChainRouting();
    testRequestDispatchUpdatesInventory();

    std::cout << "\nAll BloodBankManager tests passed!\n";
    return 0;
}