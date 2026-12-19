# PantryLink 🌱

### Surplus Food Management System

PantryLink is a C++17-based surplus-food management system designed to connect grocery stores with shelters and food banks.

The system helps reduce food waste by allowing grocery stores to register surplus food approaching its expiry date and enabling shelters to request available food.

It uses manually implemented data structures and algorithms to manage inventory, process requests, and prioritize food allocation.

## 🎯 Project Objectives

- Register and manage surplus food batches.
- Track food quantities and expiry dates.
- Register and manage shelters.
- Accept category-based and specific-item requests.
- Process shelter requests using FIFO.
- Allocate food using FEFO.
- Support partial and full request fulfillment.
- Track claims and expired food.
- Calculate inventory and donation statistics.
- Maintain records using CSV files.

## 🛠️ Technologies

| Technology | Purpose |
|---|---|
| C++17 | Main programming language |
| CSV | Data persistence |
| Git & GitHub | Version control and collaboration |
| Qt Widgets | Optional future GUI |

The primary application interface is a Command-Line Interface (CLI).

## 🧠 Data Structures and Algorithms

PantryLink demonstrates how fundamental DSA concepts can solve a practical problem.

| Data Structure / Algorithm | Application |
|---|---|
| Binary Search Tree (BST) | Search and manage food batches by batch ID |
| AVL Tree | Organize food batches by expiry date |
| Linked Queue | Process shelter requests in FIFO order |
| Custom Dynamic Array | Store and manage records |
| Insertion Sort / Selection Sort | Manually sort inventory by category |

### Important Allocation Concepts

**FIFO (First In, First Out)**

Shelter requests are processed in the order they were submitted.

**FEFO (First Expired, First Out)**

Food batches with the earliest expiry dates are prioritized during allocation.

**Partial Fulfillment**

A shelter request can receive food from multiple batches. If the available quantity is insufficient, the system records the quantity fulfilled.

## ⚙️ System Workflow

1. Grocery stores register surplus food batches.
2. The system stores batches in the inventory.
3. Shelters register and submit food requests.
4. Requests enter the linked queue.
5. The system processes requests in FIFO order.
6. Available food is allocated according to FEFO.
7. Inventory and claim records are updated.
8. Analytics are calculated.
9. Updated records are saved to CSV files.

## 📁 Planned Project Structure


PantryLink/
│
├── include/
│   ├── models.hpp
│   ├── custom_array.hpp
│   ├── avl_expiry_tree.hpp
│   ├── batch_bst.hpp
│   ├── claim_queue.hpp
│   ├── pantry_engine.hpp
│   ├── analytics.hpp
│   └── persistence.hpp
│
├── src/
│   ├── main.cpp
│   ├── custom_array.cpp
│   ├── avl_expiry_tree.cpp
│   ├── batch_bst.cpp
│   ├── claim_queue.cpp
│   ├── pantry_engine.cpp
│   ├── analytics.cpp
│   └── persistence.cpp
│
├── tests/
│   ├── test_avl.cpp
│   ├── test_bst.cpp
│   ├── test_queue.cpp
│   ├── test_sorting.cpp
│   └── test_engine.cpp
│
├── data/
│   ├── inventory.csv
│   ├── shelters.csv
│   ├── pending_claims.csv
│   ├── claim_history.csv
│   ├── allocations.csv
│   └── expired_batches.csv
│
└── README.md


*This is the planned structure. Files will be added as their respective modules are implemented.*

## 👥 Team Responsibilities

| Member | Responsibility |
|---|---|
| Member 1 | CLI, shared models, custom dynamic array and CSV persistence |
| Member 2 | AVL expiry tree and rotations |
| Member 3 | BST, inventory searching, category filtering and sorting |
| Member 4 | Linked claim queue and shelter/request validation support |
| Member 5 | Main engine, food allocation, expiry processing and analytics |

## 📌 Development Rules

To preserve the educational purpose of this DSA project:

1. Use C++17.
2. Implement the required data structures manually.
3. Do not use prohibited STL containers such as `vector`, `list`, `queue`, or `map`.
4. Do not use ready-made sorting algorithms such as `std::sort()`.
5. Use the agreed shared data models across all modules.
6. BST and AVL must reference the same `FoodBatch` objects.
7. Manage dynamically allocated memory carefully.
8. Test each module independently before integration.
9. Coordinate interface changes before merging.
10. Do not push unfinished work directly to `main`.

## 🌿 Git Branches

Each team member develops their assigned module in a separate branch.

| Member | Branch |
|---|---|
| Member 1 | `feature/cli-persistence` |
| Member 2 | `feature/avl-expiry-tree` |
| Member 3 | `feature/bst-inventory` |
| Member 4 | `feature/shelter-claim-queue` |
| Member 5 | `feature/pantry-engine` |

## 📊 Project Status

**Status:** Initial development

The project is being developed as a university Data Structures and Algorithms project.

The priority is to implement, understand, test, and integrate the required data structures correctly.


**PantryLink: Reducing food waste through efficient data structures and algorithms.**