# 🏭 Plastic Bottle Manufacturing Management System (PBMMS)

A **C++ console-based management system** developed as a Data Structures and Algorithms (DSA) semester project.

PBMMS simulates the basic operations of a plastic bottle manufacturing business. It manages products, customers, raw materials, production batches, quality inspections, and customer orders.

The main purpose of this project is to demonstrate how fundamental data structures and algorithms can be implemented manually in C++ and integrated into one practical application.

---

## 📌 Table of Contents

1. [Project Overview](#-project-overview)
2. [Features](#-features)
3. [Technologies Used](#-technologies-used)
4. [Data Structures and Algorithms](#-data-structures-and-algorithms)
5. [Project Folder Structure](#-project-folder-structure)
6. [Understanding the Source Code](#-understanding-the-source-code)
7. [How the Files Work Together](#-how-the-files-work-together)
8. [How Data Is Stored](#-how-data-is-stored)
9. [How to Compile and Run](#-how-to-compile-and-run)
10. [Important Implementation Notes](#-important-implementation-notes)
11. [Learning Outcomes](#-learning-outcomes)

---

## 📖 Project Overview

In a manufacturing business, different types of information need to be managed, such as:

- Products and available inventory
- Customer and company records
- Raw materials used in manufacturing
- Production batches
- Quality inspection results
- Customer orders

PBMMS provides a single menu-driven application to manage these records.

Each management module uses a suitable data structure according to its purpose. The application also uses text files to load and save records between program sessions.

---

## ✨ Features

### 1. Product Management
- Add new products
- Search products by Product ID
- Display all products
- Delete products
- Count total products
- Store product records using a Binary Search Tree

### 2. Customer Management
- Add new customers
- Search customers by Customer ID
- Display all customers
- Count total customers
- Handle duplicate customer IDs
- Store customer records using a Hash Table

### 3. Raw Material Management
- Add raw materials
- Search materials
- Delete materials
- Display all materials
- Count total materials

### 4. Production Management
- Manage production batch records
- Search production batches
- Display production information

### 5. Quality Inspection Management
- Manage quality inspection records
- Track checked and defective quantities
- Store inspection results

### 6. Customer Order Management
- Add customer orders
- Search orders
- Display order records
- Process orders using FIFO order

### 7. Undo Product Operation
- Track product-related operations
- View the undo stack
- View the latest operation
- Undo supported product operations

### 8. Sorting Algorithms
- Bubble Sort
- Merge Sort
- Sort products by Product ID

**Note:** The sorting module demonstrates sorting on a sample product array. It does not modify the live BST inventory.

---

## 🛠 Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Main programming language |
| GCC / MinGW | C++ compiler |
| Visual Studio Code | Development environment |
| Git | Version control |
| GitHub | Project hosting |
| Text Files | Record storage |

---

## 🧠 Data Structures and Algorithms

The project demonstrates the following DSA concepts:

| Data Structure / Algorithm | Used In | Purpose |
|---|---|---|
| Binary Search Tree (BST) | Product Management | Product insertion, searching, deletion and traversal |
| Hash Table | Customer Management | Fast customer lookup using customer IDs |
| Separate Chaining | Customer Hash Table | Handling hash collisions |
| Linked List | Raw Material Management | Dynamic material records |
| Linked List | Production Management | Dynamic production batch records |
| Linked List | Quality Inspection | Dynamic inspection records |
| Queue | Customer Order Management | Processing orders using FIFO |
| Stack | Undo Product Operation | Tracking operations for undo |
| Bubble Sort | Sorting Module | Sorting products by ID |
| Merge Sort | Sorting Module | Sorting products by ID |

The data structures are implemented manually in C++ rather than relying on ready-made implementations of these structures from the Standard Template Library.

---

## 📁 Project Folder Structure

```text
DSA Lab Semester Project/
│
├── data/
│   ├── customers.txt
│   ├── orders.txt
│   ├── production.txt
│   ├── products.txt
│   ├── qualityinspections.txt
│   └── rawmaterials.txt
│
├── models/
│   ├── Customer.h
│   ├── CustomerOrder.h
│   ├── ProductionBatch.h
│   ├── Products.h
│   ├── QualityInspection.h
│   └── RawMaterial.h
│
├── modules/
│   ├── CustomerFile.h
│   ├── CustomerOrderFile.h
│   ├── ProductFile.h
│   ├── ProductionFile.h
│   ├── QualityInspectionFile.h
│   └── RawMaterialFile.h
│
├── src/
│   └── main_menu.cpp
│
├── structures/
│   ├── CustomerHashTable.h
│   ├── OrderQueue.h
│   ├── ProductInventory.h
│   ├── ProductionList.h
│   ├── QualityInspectionList.h
│   ├── RawMaterialList.h
│   ├── SortingAlgorithms.h
│   └── UndoStack.h
│
└── README.md
```

---

## 🗂 Understanding the Source Code

The project is divided into five main parts: `src`, `models`, `structures`, `modules`, and `data`.

### 1. `src/` — Main Application

**File: `main_menu.cpp`**

This is the main entry point of the application.

Its responsibilities include:

- Including the required header files.
- Creating the main data structure objects.
- Creating file handler objects.
- Loading saved data when the application starts.
- Displaying the main menu.
- Taking user input.
- Calling the appropriate management module.
- Connecting different parts of the application.

This is the file that needs to be compiled to run PBMMS.

### 2. `models/` — Data Models

This folder contains the classes that define what information each record should store.

| File | Responsibility |
|---|---|
| `Products.h` | Defines product information such as ID, name, capacity, price and stock quantity |
| `Customer.h` | Defines customer ID, company name, contact person, phone number and address |
| `RawMaterial.h` | Defines material ID, name, quantity, price and measurement unit |
| `ProductionBatch.h` | Defines production batch information, including batch ID, product ID, quantity, date and status |
| `QualityInspection.h` | Defines inspection ID, batch ID, checked quantity, defective quantity, date and result |
| `CustomerOrder.h` | Defines order ID, customer ID, product ID, quantity, date and order status |

**In simple words:** Model classes describe the information an object contains. For example, a `Product` object contains the details of one product.

### 3. `structures/` — Data Structure Implementations

This folder contains the actual data structures used by the application.

| File | Implementation | Responsibility |
|---|---|---|
| `ProductInventory.h` | Binary Search Tree | Stores and manages products |
| `CustomerHashTable.h` | Hash Table | Stores and searches customers |
| `RawMaterialList.h` | Linked List | Manages raw materials |
| `ProductionList.h` | Linked List | Manages production batches |
| `QualityInspectionList.h` | Linked List | Manages quality inspection records |
| `OrderQueue.h` | Queue | Manages customer orders |
| `UndoStack.h` | Stack | Tracks product operations for undo |
| `SortingAlgorithms.h` | Bubble Sort and Merge Sort | Sorts a sample product array by ID |

These implementations contain the core DSA logic, such as insertion, searching, deletion, traversal, counting, enqueueing, dequeueing, pushing, popping and sorting.

### 4. `modules/` — File Handling

This folder contains the classes and functions responsible for reading and writing application records.

| File | Related Data File | Responsibility |
|---|---|---|
| `ProductFile.h` | `products.txt` | Loads, saves and displays product records |
| `CustomerFile.h` | `customers.txt` | Loads, saves and displays customer records |
| `RawMaterialFile.h` | `rawmaterials.txt` | Loads, saves and displays raw material records |
| `ProductionFile.h` | `production.txt` | Loads, saves and displays production batches |
| `QualityInspectionFile.h` | `qualityinspections.txt` | Loads, saves and displays inspection records |
| `CustomerOrderFile.h` | `orders.txt` | Loads, saves and displays customer orders |

**In simple words:** The structures folder manages data in memory, while the modules folder handles communication with saved text files.

### 5. `data/` — Data Storage

This folder contains the text files where application records are stored.

| File | Stores |
|---|---|
| `products.txt` | Product records |
| `customers.txt` | Customer records |
| `rawmaterials.txt` | Raw material records |
| `production.txt` | Production batch records |
| `qualityinspections.txt` | Quality inspection records |
| `orders.txt` | Customer order records |

The records use the pipe (`|`) character as a field separator.

Example product record:

```text
101|Plastic Bottle 500ml|500|10|200
```

Each field represents a product attribute in the order expected by the file-handling code.

---

## 🔗 How the Files Work Together

The application follows a simple layered design.

```text
                  USER
                    |
                    v
           src/main_menu.cpp
                    |
          +---------+---------+
          |                   |
          v                   v
       models/             structures/
    (Data Classes)       (DSA Logic)
          |                   |
          +---------+---------+
                    |
                    v
                modules/
             (File Handling)
                    |
                    v
                 data/
              (Text Files)
```

### Example: Adding a New Product

When a user adds a product:

1. The user selects Product Management from the main menu.
2. `main_menu.cpp` takes the product details as input.
3. A Product object is created using the class defined in `Products.h`.
4. The product is inserted into the BST implemented in `ProductInventory.h`.
5. The product file handler in `ProductFile.h` saves the record to `products.txt`.

### Example: Searching for a Customer

1. The user selects Customer Management.
2. The user enters a Customer ID.
3. The customer hash table calculates the relevant index.
4. The application searches the corresponding bucket.
5. If the customer exists, its details are displayed.

### Example: Loading Saved Data

1. The application starts.
2. `main_menu.cpp` calls the file-loading functions.
3. The file handlers read records from the `data/` folder.
4. The records are converted into their respective model objects.
5. The objects are inserted into their corresponding data structures.
6. The main menu is displayed after loading is completed.

---

## 💾 How Data Is Stored

PBMMS uses text-file handling for basic data persistence.

At application startup:

- Product records are loaded into the BST.
- Customer records are loaded into the Hash Table.
- Raw materials are loaded into their Linked List.
- Production batches are loaded into their Linked List.
- Quality inspections are loaded into their Linked List.
- Customer orders are loaded into the Queue.

Supported add operations save records to their corresponding text files.

**Important:** Not every operation currently updates the saved files. Certain deletion operations, order dequeue operations and undo operations affect the in-memory data structures without rewriting the corresponding text files. Therefore, these changes may not remain after restarting the application.

---

## ▶ How to Compile and Run

### Prerequisites

Before running the project, make sure you have:

- Windows operating system
- GCC / MinGW C++ compiler
- Visual Studio Code (recommended)

Check whether the compiler is installed:

```powershell
g++ --version
```

### Step 1: Open the Project

Open the `DSA Lab Semester Project` folder in Visual Studio Code.

### Step 2: Open the Terminal

Navigate to the `src` directory:

```powershell
cd "DSA Lab Semester Project\src"
```

### Step 3: Compile the Application

```powershell
g++ main_menu.cpp -o main_menu
```

### Step 4: Run the Application

```powershell
.\main_menu
```

The application will load the available saved records and display the main menu.

**Important:** Run the application while the terminal is inside the `src` directory. The program uses relative file paths, so running it from another working directory may prevent it from finding the saved data files.

---

## 📝 Important Implementation Notes

- The project uses manually implemented data structures for its core DSA functionality.
- Duplicate IDs are rejected in the relevant data structures where duplicate checking is implemented.
- The sorting demonstration uses a sample array and does not modify the live product inventory.
- The Undo Stack supports product-related operations implemented in the project.
- Some deletion, dequeue and undo operations are currently limited to in-memory changes and do not rewrite saved text files.
- The application is a console-based educational project, not a production-ready commercial manufacturing system.

---

## 🎓 Learning Outcomes

Through this project, the following concepts are demonstrated:

- Object-Oriented Programming in C++.
- Classes, objects and header files.
- Pointers and dynamic memory allocation.
- Manual implementation of Linked Lists.
- Binary Search Trees and tree traversal.
- Hashing and collision handling.
- Stack and Queue operations.
- Bubble Sort and Merge Sort.
- File input/output operations.
- Integration of multiple data structures into one application.

---

## 📌 Project Information

| Detail | Information |
|---|---|
| Project Name | Plastic Bottle Manufacturing Management System |
| Abbreviation | PBMMS |
| Project Type | DSA Semester Project |
| Language | C++ |
| Application | Console-Based |
| Development Environment | Visual Studio Code |
| Compiler | GCC / MinGW |

---

**PBMMS — Applying Data Structures and Algorithms to a Real-World Manufacturing Management Scenario.**