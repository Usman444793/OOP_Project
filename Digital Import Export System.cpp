#include <iostream> //For Basic Input Output Operations
#include <thread>  //For Thread Handling
#include <chrono>
#include <string> // For Handling String
#include<stdlib.h> 
#include <fstream>
#include <limits>
using namespace std;
class Time {
public:
    void delay(int n) { // Delay functtion to simulate processing time
        this_thread::sleep_for(chrono::seconds(n)); //Delays this process for n seconds
    }
};
class Client {          // Client class stores basic client/company information
    // Demonstrates encapsulation by keeping data members private
private:
    string companyName; // Name of the client company
    string contactNo;  // Contact number of the client
public:
    void SetCompanyName() {       // Takes company name input from user
        cout << "Enter Company Name of Client: ";
        getline(cin >> ws, companyName);
        cout << endl;
    }
    void SetContactInfo() {     // Takes and validates contact number from user
        while (true) {
            cout << "Enter Contact No(In the Format:03xx-xxxxxxx): ";
            cin >> contactNo;
            if (contactNo.length() == 12) {
                break;
            }
            else {
                cout << "Invalid Contact Number" << endl;
            }
        }
    }
    void DisplayDetails() {
        cout << "____________________\n\n";
        cout << "Company Name: " << companyName << endl;
        cout << "Contact Number: " << contactNo << endl;
        cout << "____________________\n\n";
    }

    // File persistence for Client
    void Save(std::ofstream& ofs) const {
        ofs << companyName << '\n'
            << contactNo << '\n';
    }
    void Load(std::ifstream& ifs) {
        std::getline(ifs, companyName);
        std::getline(ifs, contactNo);
    }
};
class Shipment {
private:
    int status;     // 0 = Placed, 1 = Shipped, 2 = Delivered
public:
    Shipment() {
        status = 0;
    }
    void OrderPlaced() {
        status = 0;
        cout << "Order has been placed successfully.\n";
    }
    void OrderShipped() {
        status = 1;
        cout << "Your shipment is on the way.\n";
    }
    void OrderDelivered() {
        status = 2;
        cout << "Order has been delivered successfully.\n";
    }
    void ShowStatus() {
        if (status == 0)
            cout << "Export Shipment Status: Order Placed\n";
        else if (status == 1)
            cout << "Export Shipment Status: Order Shipped\n";
        else
            cout << "Export Shipment Status: Order Delivered\n";
    }

    // optional persistence for shipment status (simple)
    void Save(std::ofstream& ofs) const {
        ofs << status << '\n';
    }
    void Load(std::ifstream& ifs) {
        ifs >> status;
        ifs.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
};

class Product {     // Product class represents a single product in the system
    // Admin creates products and Staff manages their quantity
private:
    string productName;    // Name of the product
    string productType;   // Type/category of the product
    double price = 0.0;    // Price per unit 
    int quantity = 0;    // Available quantity (kept private for safety)
public:
    void InputProductDetails() {       // Inputs product details from user
        cout << "Enter Product Name: ";
        getline(cin >> ws, productName);
        cout << "Enter Product Type: ";
        getline(cin >> ws, productType);
        cout << "Enter Price($): ";
        cin >> price;
        cout << "Enter Quantity: ";
        cin >> quantity;
    }
    int& GetQuantity() {  // Returns quantity by reference so it can be modified by Import/Export
        return quantity;
    }
    double& GetPrice() {  // Returns price of the product
        return price;
    }
    Shipment* shipment;   // pointer (safe here)
    Product() {
        shipment = new Shipment();   // create shipment per product
    }
    Shipment& GetShipment() {      //returns shipment of product
        return *shipment;
    }
    void DisplayProductDetails() {
        cout << "____________________\n\n";
        cout << "Product Name: " << productName << endl;
        cout << "Product Type: " << productType << endl;
        cout << "Price: " << price << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "____________________\n\n";
    }
    ~Product() {
        delete shipment;   // clean up
    }

    // File persistence for Product
    void Save(std::ofstream& ofs) const {
        ofs << productName << '\n'
            << productType << '\n'
            << price << '\n'
            << quantity << '\n';
        // persist shipment status if needed
        if (shipment) shipment->Save(ofs);
    }
    void Load(std::ifstream& ifs) {
        std::getline(ifs, productName);
        std::getline(ifs, productType);
        ifs >> price >> quantity;
        ifs.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // load shipment status if present
        if (shipment) shipment->Load(ifs);
    }
};
// Import class handles importing goods and updating product quantity
class Import {
private:
    int impqty = 0;                    // Quantity to import
    int shipmentCharges = 0;     // Shipment cost for import
public:
    void ImportGoods(int& quantity) {
        cout << "Enter quantity to import: ";
        cin >> impqty;
        cout << "Enter the shipment charges: ";
        cin >> shipmentCharges;  // Increases product quantity after import
        quantity += impqty;
        cout << impqty << " Units Imported Successfully " << endl;
    }
    int& Importshipment() {          // Returns import shipment charges
        return shipmentCharges;
    }
    int& getImportQty() {
        return impqty;
    }
};
class Export {           // Export class handles exporting goods from available stock
private:
    int expqty = 0;                             // Quantity to export
    int ExportshipmentCharges = 0;        // Shipment cost for export
public:
    void ExportGoods(int& quantity) {    // Decreases product quantity after export
        cout << "Enter quantity to Export: ";
        cin >> expqty;
        cout << "Enter the shipment charges: ";
        cin >> ExportshipmentCharges;
        if (expqty <= quantity) {
            quantity -= expqty;
        }
        else {
            cout << "Not enough product available" << endl;
        }
    }
    int& Exportshipment() {            // Returns export shipment charges
        return ExportshipmentCharges;
    }
    int& getExportQty() {             // Returns export quantity
        return expqty;
    }
};
class costCalculation {    // costCalculation class calculates total cost of a product
    // Uses product price, quantity, and shipment charges
private:
    double ImportTotalCost = 0.0;    // Total cost for import
    double ExportTotalCost = 0.0;   // Total cost for export
public:
    void TotalImportPrice(double& price, int& impqty, int& Importshipment) {  // Calculates total price including shipment for import
        ImportTotalCost = Importshipment + (price * impqty);
    }
    void TotalExportPrice(double& price, int& expqty, int& ExportShipment) {  // Calculates total price including shipment for import
        ExportTotalCost = ExportShipment + (price * expqty);
    }
    void DisplayImportCost() {         // Displays the calculated total cost for import
        cout << "Your Total Cost for Import is: " << ImportTotalCost << endl;
    }
    void DisplayExportCost() {        // Displays the calculated total cost for export
        cout << "Your Total Cost for Export is: " << ExportTotalCost << endl;
    }
};
class Report {
public:
    void report(Client& c, Product& p, costCalculation& cc, int& impqty, int& expqty) {
        cout << "_____________________\n\n";  // Displays a report of client, product, and cost details
        c.DisplayDetails();         // Display client details
        p.DisplayProductDetails(); // Display product details
        if (impqty > 0) {
            cout << "Imported Quantity: " << impqty << endl;   // Get import quantity
            cc.DisplayImportCost();   // Display import cost
        }
        if (expqty > 0) {
            cout << "Exported Quantity: " << expqty << endl;  // Get export quantity
            cc.DisplayExportCost();  // Display export cost
        }
        cout << "____________________\n\n";
        if (impqty > 0) {
            cout << impqty << " Units Imported Successfully " << endl;
        }
        if (expqty > 0) {
            cout << expqty << " Units Exported Successfully " << endl;
            p.GetShipment().ShowStatus();
        }
    }
};

// --- Persistence helpers ---
// Save and Load all clients/products to a simple text file.
// Format:
// <clientCount>\n
// for each client: <companyName>\n<contactNo>\n
// <productCount>\n
// for each product: <productName>\n<productType>\n<price>\n<quantity>\n<shipmentStatus>\n

void SaveAll(const std::string& filename, Client clients[], int clientCount, Product products[], int productCount) {
    std::ofstream ofs(filename);
    if (!ofs) {
        cout << "Failed to open file for writing: " << filename << '\n';
        return;
    }
    ofs << clientCount << '\n';
    for (int i = 0; i < clientCount; ++i) clients[i].Save(ofs);

    ofs << productCount << '\n';
    for (int i = 0; i < productCount; ++i) products[i].Save(ofs);
}

void LoadAll(const std::string& filename, Client clients[], int& clientCount, Product products[], int& productCount) {
    std::ifstream ifs(filename);
    if (!ifs) {
        // no file yet is fine for first run
        return;
    }

    ifs >> clientCount;
    ifs.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    for (int i = 0; i < clientCount; ++i) clients[i].Load(ifs);

    ifs >> productCount;
    ifs.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    for (int i = 0; i < productCount; ++i) {
        products[i].Load(ifs);
    }
}

// Static pointers used by SaveOnExit to access arrays created in main
static Client* g_clients_ptr = nullptr;
static int* g_clientCount_ptr = nullptr;
static Product* g_products_ptr = nullptr;
static int* g_productCount_ptr = nullptr;

void SaveOnExit() {
    if (g_clients_ptr && g_products_ptr && g_clientCount_ptr && g_productCount_ptr) {
        SaveAll("data.txt", g_clients_ptr, *g_clientCount_ptr, g_products_ptr, *g_productCount_ptr);
        cout << "\nData saved to data.txt\n";
    }
}

void RegisterSaveOnExit(Client* clients, int* clientCount, Product* products, int* productCount) {
    g_clients_ptr = clients;
    g_clientCount_ptr = clientCount;
    g_products_ptr = products;
    g_productCount_ptr = productCount;
    std::atexit(SaveOnExit);
}
// --- End persistence helpers ---

class Admin {
    // Admin class inherits Client and Product
// Admin is responsible for adding products to the system
public:
    void addProducts(Product p[], int& count) {
        // Adds a new product,clients to the product array 
        // Product count is updated using reference parameter                
        if (count >= 50) {
            cout << "Max Product Limit Reached" << endl;
        }
        p[count].InputProductDetails();
        count++;
        cout << "Product added successfully!" << endl;
        Time wait;
        wait.delay(2);
        system("CLS");
        cout << "----------Digital Inventory Management System----------" << endl;
    }
    void addClient(Client clients[], int& clientCount) {
        if (clientCount >= 50) {             // Limit to 50 clients
            cout << "Client limit reached!" << endl;
            return;
        }
        clients[clientCount].SetCompanyName();
        clients[clientCount].SetContactInfo();
        clientCount++;
        cout << "Client added successfully! ID: " << clientCount + 1 << endl;
        Time wait;
        wait.delay(2);
        system("CLS");
        cout << "----------Digital Inventory Management System----------" << endl;
    }
};
class Staff : public Import, public Export, public costCalculation {  // Staff class allows staff members to manage products
    // Staff can import, export, view details, and calculate cost
public:
    void showClients(Client clients[], int clientCount) {
        cout << "\nAvailable Clients:\n";        // Displays list of clients
        for (int i = 0; i < clientCount; i++) {
            cout << "Client ID: " << i + 1 << endl;
            clients[i].DisplayDetails();
            cout << endl;
        }
    }
    // Displays product & client list and allows staff to perform operations
    void StaffRole(Product p[], int& productCount, Client clients[], int& clientCount) {
        string ask;
        cout << "\nAvailable Products:\n";
        for (int i = 0; i < productCount; i++) {
            cout << "\nID: " << i + 1 << endl;
            p[i].DisplayProductDetails();
        }
        int id;
        do {
            cout << "\nEnter Product ID to manage: ";
            cin >> id;
            if (id < 1 || id > productCount) {
                cout << "Invalid Product ID!" << endl;
            }
        } while (id < 1 || id > productCount);
        Time wait;
        wait.delay(2);
        system("CLS");
        cout << "----------Digital Inventory Management System----------" << endl;
        int clientID;
        showClients(clients, clientCount);
        do {
            cout << "Select Client ID: ";
            cin >> clientID;
            if (clientID < 1 || clientID > clientCount) {
                cout << "Invalid Client ID!" << endl;
            }
        } while (clientID < 1 || clientID > clientCount);
        wait.delay(2);
        system("CLS");
        cout << "----------Digital Inventory Management System----------" << endl;
        Client& activeClient = clients[clientID - 1];
        Product& product = p[id - 1];
        cout << "\nSelected Product:\n";
        product.DisplayProductDetails();
        cout << "\nSelected Client:\n";
        activeClient.DisplayDetails();
        while (true) {
            cout << "\nEnter 'import', 'export', 'details','shipment','report','exit' or 'Quit the system': ";
            cin >> ask;
            cout << endl;
            if (ask == "import") {
                Import::ImportGoods(product.GetQuantity());
                double productPrice = product.GetPrice();
                int productQuantity = Import::getImportQty();
                int importShipmentCharges = Import::Importshipment();
                costCalculation::TotalImportPrice(productPrice, productQuantity, importShipmentCharges);
            }
            else if (ask == "export") {
                Export::ExportGoods(product.GetQuantity());
                double productPrice = product.GetPrice();
                int productQuantity = Export::getExportQty();
                int exportShipmentCharges = Export::Exportshipment();
                costCalculation::TotalExportPrice(productPrice, productQuantity, exportShipmentCharges);
            }
            else if (ask == "details") {
                system("CLS");
                cout << "----------Digital Import Export Management System----------" << endl;
                product.DisplayProductDetails();
            }
            else if (ask == "shipment") {
                Shipment& s = product.GetShipment();
                int choice;
                system("CLS");
                cout << "----------Digital Import Export Management System----------" << endl;
                while (true)
                {
                    cout << "1. Place Order\n2. Ship Order\n3. Deliver Order\n4. Cancel Order\nChoice: ";
                    cin >> choice;
                    if (choice == 1) {
                        s.OrderPlaced();
                        break;
                    }
                    else if (choice == 2) {
                        s.OrderShipped();
                        break;
                    }
                    else if (choice == 3) {
                        s.OrderDelivered();
                        break;
                    }
                    else if (choice == 4) {
                        cout << "Order has been canceled." << endl;
                        break;
                    }
                    else {
                        cout << "Enter a valid choice!" << endl;
                    }
                }
            }
            else if (ask == "report") {
                system("CLS");
                cout << "----------Digital Import Export Management System----------" << endl;
                Report r;
                r.report(activeClient, product, *this, Import::getImportQty(), Export::getExportQty());    //this is used to point towards current object of costCalculation(non-static member)
            }
            else if (ask == "exit") {
                system("CLS");
                cout << "----------Digital Import Export Management System----------" << endl;
                break;
            }
            else if (ask == "Quit") {
                exit(0);
            }
            else {
                cout << "Invalid!" << endl;
            }
        }
    }
};
// Login class handles authentication for Admin and Staff
// Role-based access is provided after successful login
class Login {
private:
    string username;
    string password;
public:
    // Authenticates user and redirects to Admin or Staff menu
    void Authentication(Product p[], int& productCount, Client clients[], int& clientCount) {
        while (true) {
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;
            cout << endl;
            cout << "Authenticating..." << endl;
            Time t;
            t.delay(3);
            system("CLS");
            cout << "----------Digital Import Export Management System----------" << endl;
            if (username == "admin" && password == "admin123") {
                cout << "Authentication successful!" << endl;
                cout << "Welcome, Admin!" << endl;
                Admin a;
                int choice;
                do {
                    cout << "1. Add Client\n2. Add Product\n3. Exit program\n4. Any other key to exit\nChoice: ";
                    cin >> choice;
                    system("CLS");
                    cout << "----------Digital Import Export Management System----------" << endl;
                    if (choice == 1) {
                        a.addClient(clients, clientCount);
                    }
                    else if (choice == 2) {
                        int clientID = 0;
                        a.addProducts(p, productCount);
                    }
                    else if (choice == 3) {
                        // calling exit will trigger SaveOnExit because of atexit registration
                        exit(0);
                    }
                    else {
                        system("CLS");
                        cout << "----------Digital Import Export Management System----------" << endl;
                        break;
                    }
                } while (choice == 1 || choice == 2);
            }
            else if (username == "user" && password == "user123") {
                cout << "Authentication successful!" << endl;
                cout << "Welcome, Staff!" << endl;
                Staff s;
                s.StaffRole(p, productCount, clients, clientCount);
            }
            else {
                cout << "Authentication failed!" << endl;
                cout << "Invalid username or password." << endl;
            }
        }
    }
};
// Main function: Entry point of the program
// Initializes product storage and starts authentication process
int main()
{
    cout << "----------Digital Inventory Management System----------" << endl;
    Product p[50];
    int productCount = 0;
    Client c[50];
    int clientCount = 0;

    // Load existing data (if any) and register save-on-exit
    LoadAll("data.txt", c, clientCount, p, productCount);
    RegisterSaveOnExit(c, &clientCount, p, &productCount);

    Login l;
    l.Authentication(p, productCount, c, clientCount);
    // if Authentication ever returns, save one last time (also covered by atexit)
    SaveAll("data.txt", c, clientCount, p, productCount);
    return 0;
}