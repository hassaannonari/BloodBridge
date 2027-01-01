# 🩸 BloodBridge
### Blood Bank & Cold-Chain Management System

**BloodBridge** is a C++17-based Blood Bank Management and Cold-Chain Routing System designed to manage donors, hospitals, blood inventory, and emergency blood requests.

The project combines a custom-built data structures library with a desktop graphical user interface powered by **wxWidgets**. Its core focuses on implementing fundamental data structures and algorithms from scratch, demonstrating their practical application in a real-world blood bank management scenario.

---

## ✨ Key Features

- **Custom Data Structures:** Implements foundational data structures using templates, pointers, and manual dynamic memory management rather than relying on STL containers.
- **Efficient Record Management:** Uses a separate-chaining hash table for efficient donor, hospital, and blood unit lookups.
- **Priority-Based Processing:** Uses a binary min-heap to prioritize urgent blood requests and manage time-sensitive operations.
- **Hospital Network Graph:** Represents connections between hospitals and blood banks using a weighted adjacency-list graph.
- **Shortest-Path Routing:** Implements Dijkstra's algorithm to identify efficient routes between locations.
- **Graph Traversal:** Uses Breadth-First Search (BFS) to check network connectivity.
- **Desktop Application:** Provides a graphical interface built with wxWidgets for interacting with the system.
- **Data Persistence:** Organizes application records using CSV-based file storage.

---

## 🧠 Data Structures & Algorithms

One of the primary objectives of BloodBridge is to demonstrate how custom data structures can support a practical software system.

| Data Structure / Algorithm | Application |
|---|---|
| Dynamic Array | Flexible storage and management of records |
| Linked List | Node-based data storage |
| Hash Table | Fast lookup of donors, hospitals, and blood units |
| Stack | Last-in, first-out data management |
| Queue | First-in, first-out processing |
| Binary Min-Heap | Priority-based request processing |
| Graph (Adjacency List) | Hospital and blood bank network |
| BFS | Network connectivity traversal |
| Dijkstra's Algorithm | Shortest-path route calculation |

### Custom Data Structures

The project includes a custom data structures library under `src/ds/`. These implementations are designed to demonstrate the underlying logic of common data structures, including memory allocation, insertion, deletion, traversal, searching, and priority management.

> **Design Goal:** Keep the core data structures and business logic independent of the graphical interface.

---

## 🏗️ Project Architecture

BloodBridge follows a modular architecture that separates the application's responsibilities into distinct layers.

| Layer | Responsibility |
|---|---|
| `models/` | Represents core entities such as donors, hospitals, blood units, and requests. |
| `ds/` | Contains custom data structures and algorithm implementations. |
| `core/` | Handles system management, business logic, routing, and persistence. |
| `ui/` | Provides the desktop graphical interface using wxWidgets. |
| `tests/` | Contains test drivers for validating data structures and application components. |

---

## 📁 Project Structure

```text
BloodBridge/
│
├── data/                       # CSV-based application data
│
├── src/
│   ├── core/                   # Business logic and system managers
│   │
│   ├── ds/                     # Custom data structures and algorithms
│   │   ├── CustomString.h
│   │   ├── DynamicArray.h
│   │   ├── HashTable.h
│   │   ├── LinkedList.h
│   │   ├── Queue.h
│   │   ├── Stack.h
│   │   ├── Graph.h
│   │   └── MinHeap.h
│   │
│   ├── models/                 # Domain entities
│   │   ├── Donor.h
│   │   ├── Hospital.h
│   │   ├── BloodUnit.h
│   │   └── BloodRequest.h
│   │
│   └── ui/                     # wxWidgets desktop interface
│
├── tests/                      # Test programs
│   ├── test_ds.cpp
│   ├── test_storage.cpp
│   └── benchmark.cpp
│
├── .gitignore
├── Makefile
└── README.md
```

---

## 🛠️ Technology Stack

| Technology | Purpose |
|---|---|
| **C++17** | Core application development |
| **wxWidgets 3.4** | Desktop graphical user interface |
| **GNU GCC** | C++ compilation |
| **GNU Make** | Build automation |
| **MSYS2 UCRT64** | Windows development environment |
| **CSV** | Data storage and persistence |

---

## ⚙️ Installation & Setup

### 1. Prerequisites

Install the following tools:

- GCC compiler with C++17 support
- GNU Make
- wxWidgets 3.4 development libraries
- MSYS2 with the UCRT64 environment (recommended for Windows)

### 2. Clone the Repository

```bash
git clone <YOUR_REPOSITORY_URL>
cd BloodBridge
```

### 3. Verify Dependencies

Run these commands in the **MSYS2 UCRT64 terminal**:

```bash
g++ --version
make --version
wx-config --version
```

### 4. Build the Project

```bash
make clean
make
```

### 5. Run the Application

```bash
make run
```

**Note:** Ensure the required wxWidgets and compiler runtime DLLs are available in your system's executable search path when running the application on Windows.

---

## 🧪 Testing

The project includes separate test programs for validating important components.

| Test File | Purpose |
|---|---|
| `test_ds.cpp` | Tests custom data structures |
| `test_storage.cpp` | Tests file storage functionality |
| `benchmark.cpp` | Evaluates performance of selected operations |

Run tests using the build instructions or targets defined in the Makefile.

---

## 🎯 Project Objectives

BloodBridge was developed to demonstrate the practical application of Data Structures and Algorithms through a domain-oriented software engineering project.

The main objectives are:

1. Implement fundamental data structures from scratch.
2. Apply searching and sorting-related techniques to practical data management.
3. Use hashing for efficient record retrieval.
4. Apply priority queues to time-sensitive blood request processing.
5. Model hospital connectivity using graph data structures.
6. Implement graph traversal and shortest-path algorithms.
7. Develop a desktop application with a modular architecture.
8. Support persistent storage of application records.

---

## 🚀 Future Improvements

Potential extensions include:

- Real-time blood inventory synchronization.
- Advanced donor and hospital management.
- Expiry alerts and automated inventory monitoring.
- Interactive map-based hospital routing.
- Enhanced reporting and analytics.
- Database integration.
- Role-based authentication and access control.

---

## 👨‍💻 Development

BloodBridge is an academic software engineering project focused on custom data structures, algorithm design, and desktop application development.

**Project:** BloodBridge – Blood Bank & Cold-Chain Management System  
**Language:** C++17  
**GUI Framework:** wxWidgets  
**Build System:** GNU Make

---

*Built with C++ and a focus on understanding the data structures and algorithms that power real-world software systems.*