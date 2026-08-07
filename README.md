# 📦 Digital Import Export Management System

A console-based **Digital Import Export Management System** developed in **C++** using Object-Oriented Programming (OOP) principles. The application allows administrators and staff members to manage clients, products, imports, exports, shipment tracking, inventory, and reports with persistent file storage.

---

## 🚀 Features

### 👨‍💼 Admin
- Secure admin login
- Add new clients
- Add new products
- Automatically save data on program exit

### 👷 Staff
- Secure staff login
- View available clients
- View product inventory
- Import products
- Export products
- Shipment management
- Generate reports
- Display product details

### 📦 Shipment Tracking
- Order Placed
- Order Shipped
- Order Delivered
- Shipment status tracking

### 📊 Reports
- Client Information
- Product Details
- Imported Quantity
- Exported Quantity
- Import Cost
- Export Cost
- Shipment Status

### 💾 Data Persistence
- Automatic loading of saved data
- Automatic saving before program exit
- Uses `data.txt` for storage

---

## 🛠 Technologies Used

- C++
- Object-Oriented Programming
- File Handling
- STL
- Multithreading (`<thread>`)
- Chrono Library
- Console Application

---

## 📚 OOP Concepts Implemented

- ✅ Classes & Objects
- ✅ Encapsulation
- ✅ Inheritance
- ✅ Composition
- ✅ Dynamic Memory Allocation
- ✅ Constructors & Destructors
- ✅ References
- ✅ File Persistence

---

## 📂 Project Structure

```
Digital-Import-Export-Management-System/
│
├── main.cpp
├── data.txt
└── README.md
```

---

## 🔐 Default Login Credentials

### Admin

Username:
```
admin
```

Password:
```
admin123
```

### Staff

Username:
```
user
```

Password:
```
user123
```

---

## 📋 System Workflow

1. Launch the application
2. Login as Admin or Staff
3. Admin adds clients and products
4. Staff selects a client and product
5. Perform Import or Export operations
6. Update shipment status
7. Generate reports
8. Data is automatically saved before exit

---

## 📈 Major Modules

- Authentication
- Client Management
- Product Management
- Inventory Management
- Import Module
- Export Module
- Shipment Tracking
- Cost Calculation
- Report Generation
- Data Persistence

---

## ⚙️ Compilation

Using g++:

```bash
g++ main.cpp -o InventorySystem -std=c++17
```

Run:

```bash
./InventorySystem
```

Windows (MinGW):

```bash
g++ main.cpp -o InventorySystem.exe
InventorySystem.exe
```

---

## 📌 Future Improvements

- Password encryption
- Database integration (MySQL/SQLite)
- GUI using Qt or C#
- Barcode support
- Sales analytics dashboard
- Product search and filtering
- Multiple user accounts
- Export reports to PDF/Excel

---

## 👨‍💻 Author

**Muhammad Usman Amjad**

Software Engineering Student

University of Agriculture Faisalabad

GitHub: https://github.com/Usman444793

---

## 📄 License

This project is developed for educational purposes and learning Object-Oriented Programming concepts.
