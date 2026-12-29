# BloodBridge

**BloodBridge** is a C++ blood bank management and cold-chain routing system built with a **custom, zero-STL data structures library** and a **wxWidgets** desktop GUI.

## Key Features
- **Zero-STL Core:** All foundational data structures are manually implemented using templates and dynamic memory management (`new[]` / `delete[]`, node pointers) without relying on STL containers.
- **Fast ID Lookup:** Separate-chaining hash table for O(1) average lookup of donors, hospitals, and blood units.
- **Priority Dispatching:** Binary min-heap for urgent blood requests, soonest-expiring units, and Dijkstra's priority queue.
- **Cold-Chain Routing:** Weighted adjacency-list graph supporting BFS connectivity checks and Dijkstra's shortest-path routing between hospitals and blood banks.
- **Desktop GUI:** Built with wxWidgets, cleanly separated from the core data structures and domain logic.

## Project Structure
```text
BLOODBRIDGE/
├── data/               # CSV files for persistence
├── src/
│   ├── core/           # System managers, routing logic, and CSV I/O
│   ├── ds/             # Custom zero-STL data structures
│   ├── models/         # Domain models (Donor, Hospital, BloodUnit, BloodRequest)
│   └── ui/             # wxWidgets GUI panels and windows
├── tests/              # Data structure test drivers
├── .gitignore
├── Makefile
└── README.md