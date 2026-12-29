# TMR Solutions Hub

## Project Overview

TMR Solutions Hub is a console-based IT solutions and customer request management system developed in C++ as a Data Structures and Algorithms (DSA) lab project.

The application allows customers to explore IT products and services, request consultations, submit custom software requirements, and track their requests. It also provides an administrator portal for managing products and processing customer requests.

## Key Features

### Customer Portal

- Explore available IT products and services.
- View products in alphabetical order.
- Search products by name or keyword.
- Access recently viewed products.
- Request consultation meetings.
- Submit custom software requirements.
- Track requests using unique reference IDs.

### Administrator Portal

- Secure login for classroom demonstration.
- Add, edit, archive and restore products.
- View customer requests.
- Process pending requests in FIFO order.
- Update request statuses.
- View pending queue and system statistics.

## Data Structures Implemented

| Data Structure | Implementation | Purpose |
|---|---|---|
| Singly Linked List | ProductList, RequestList | Store complete product and request records |
| Binary Search Tree | ProductBST | Product searching and alphabetical display |
| Queue | PendingQueue | Process customer requests in FIFO order |
| Stack | ProductStack | Maintain recently viewed products in LIFO order |

All four data structures are manually implemented using nodes, pointers and dynamic memory allocation.

## Time Complexity

| Operation | Complexity |
|---|---|
| Linked List Insertion at Tail | O(1) |
| Linked List Searching | O(n) |
| BST Searching — Average | O(log n) |
| BST Searching — Worst | O(n) |
| BST In-order Traversal | O(n) |
| Queue Enqueue | O(1) |
| Queue Dequeue | O(1) |
| Stack Push | O(1) |
| Stack Pop | O(1) |

## Technologies Used

- C++
- Object-Oriented Programming
- Data Structures and Algorithms
- File Handling
- Visual Studio Code
- MinGW G++ Compiler

## Project Structure

```text
TMR-Solutions-Hub/
├── main.cpp
├── Application.h
├── DataStructures.h
├── data/
│   ├── products.txt
│   └── requests.txt
├── .vscode/
│   └── tasks.json
└── README.md
```

## How to Run

### Prerequisites

- Visual Studio Code
- C/C++ Extension
- MinGW G++ Compiler

### Compilation

Open the terminal inside the project folder:

```bash
g++ -std=c++11 main.cpp -o TMR.exe
```

### Execution

```powershell
.\TMR.exe
```

## Administrator Login

Demo credentials:

- Username: `admin`
- Password: `tmr123`

These credentials are intended for academic demonstration only.

## Request Management Workflow

```text
Customer Submits Request
          |
Generate Unique Reference ID
          |
Store Request in Linked List
          |
Add Request ID to Queue
          |
Save Record to File
          |
Administrator Processes Request
          |
Update Request Status
          |
Customer Tracks Request
```

## Request Statuses

- Pending
- Under Review
- Contacted
- Closed

## File Handling

The application uses C++ file handling to maintain persistent records without requiring an external database.

- `products.txt` stores product information.
- `requests.txt` stores customer requests and statuses.

When the application restarts, saved records are loaded and the required data structures are reconstructed.

## Concepts Demonstrated

- Singly Linked Lists
- Binary Search Trees
- In-order and Post-order Traversal
- FIFO and LIFO Principles
- Linear and BST Searching
- Dynamic Memory Allocation
- Pointers and Structures
- Recursion
- Constructors and Destructors
- Encapsulation
- Input Validation
- Persistent File Storage

## Future Enhancements

- Graphical User Interface
- Database Integration
- Secure User Authentication
- Online Customer Portal
- Automated Email Notifications
- Self-Balancing Binary Search Tree
- Priority-Based Request Management

## Academic Purpose

This project demonstrates the practical application of fundamental data structures and algorithms in a real-world business management scenario.

## Conclusion

TMR Solutions Hub combines multiple data structures within a single application, demonstrating how different structures can efficiently handle record storage, searching, request processing and browsing history.

---

**Developed as a Data Structures and Algorithms Lab Project.**
