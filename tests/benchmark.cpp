#include <iostream>
#include <chrono>
#include "../src/core/BloodBankManager.h"

int main() {
    const int N = 10000;
    BloodBankManager manager(10);

    // Populate N donors
    for (int i = 1; i <= N; i++) {
        manager.addDonor(Donor(i, "Donor", "O+", "0300-0000000", "Lahore", "2026-10-01", i % 10));
    }

    const int targetId = N; // Worst-case for Linear Search
    const int TRIALS = 1000;

    // 1. Linear Search on donorIds DynamicArray
    const DynamicArray<int>& ids = manager.getDonorIds();
    auto t1 = std::chrono::high_resolution_clock::now();
    volatile int foundLinear = 0;
    for (int t = 0; t < TRIALS; t++) {
        for (int i = 0; i < ids.size(); i++) {
            if (ids[i] == targetId) {
                foundLinear = ids[i];
                break;
            }
        }
    }
    auto t2 = std::chrono::high_resolution_clock::now();
    double linearMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

    // 2. HashTable Lookup via BloodBankManager::findDonor
    auto t3 = std::chrono::high_resolution_clock::now();
    volatile int foundHash = 0;
    for (int t = 0; t < TRIALS; t++) {
        Donor* d = manager.findDonor(targetId);
        if (d) foundHash = d->getId();
    }
    auto t4 = std::chrono::high_resolution_clock::now();
    double hashMs = std::chrono::duration<double, std::milli>(t4 - t3).count();

    std::cout << "=== Search Benchmark (N=" << N << ", Trials=" << TRIALS << ") ===\n";
    std::cout << "Linear Search O(n)   : " << linearMs << " ms (found=" << foundLinear << ")\n";
    std::cout << "HashTable Lookup O(1): " << hashMs   << " ms (found=" << foundHash   << ")\n";
    std::cout << "Speedup              : " << (hashMs > 0 ? linearMs / hashMs : 0) << "x faster\n";
    return 0;
}