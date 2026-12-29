#ifndef APPLICATION_H
#define APPLICATION_H

#include <iostream>
#include <fstream>
#include <string>
#include "DataStructures.h"
using namespace std;

// Application connects the four data structures to menus and text files.
class Application {
    ProductList products;
    RequestList requests;
    ProductBST tree;
    PendingQueue pending;
    ProductStack history;
    int nextProductId, nextRequestId;

    // ---------------- INPUT AND SIMPLE CHECKS ----------------
    int number(string message, int smallest, int largest) {
        int value;
        while (true) {
            cout << message;
            if (cin >> value) {
                cin.ignore(10000, '\n');
                if (value >= smallest && value <= largest) { return value; }
            } else {
                if (cin.eof()) { return 0; }
                cin.clear();
                cin.ignore(10000, '\n');
            }
            cout << "Invalid choice. Try again.\n";
        }
    }
    string text(string message) {
        string value;
        cout << message;
        getline(cin, value); // Unlike cin >> value, this also reads spaces.
        return value;
    }
    string required(string message) {
        string value;
        do {
            value = text(message);
            if (cin.eof()) { return ""; }
            if (value != "" && value.length() <= 300) { return value; }
            cout << "Please enter 1 to 300 characters.\n";
        } while (true);
    }
    bool contains(string whole, string part) {
        whole = lowerText(whole);
        part = lowerText(part);
        if (part == "" || part.length() > whole.length()) { return false; }
        for (int i = 0; i <= (int)(whole.length() - part.length()); i++) {
            int j = 0;
            while (j < (int)part.length() && whole[i + j] == part[j]) { j++; }
            if (j == (int)part.length()) { return true; }
        }
        return false;
    }
    bool validPhone(string phone) {
        int digits = 0;
        for (int i = 0; i < (int)phone.length(); i++) {
            if (phone[i] >= '0' && phone[i] <= '9') { digits++; }
            else if (phone[i] != '+' && phone[i] != '-' && phone[i] != ' ') { return false; }
        }
        return digits >= 7 && digits <= 15;
    }
    bool validDate(string date) {
        if (date.length() != 10 || date[4] != '-' || date[7] != '-') { return false; }
        for (int i = 0; i < 10; i++) {
            if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) { return false; }
        }
        int year = (date[0]-'0')*1000 + (date[1]-'0')*100 + (date[2]-'0')*10 + date[3]-'0';
        int month = (date[5]-'0')*10 + date[6]-'0';
        int day = (date[8]-'0')*10 + date[9]-'0';
        if (year < 2000 || year > 2100 || month < 1 || month > 12) { return false; }
        int days[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
        if (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) {
            days[2] = 29;
        }
        return day >= 1 && day <= days[month];
    }
    int refNumber(string ref) {
        ref = lowerText(ref);
        if (ref.length() < 5 || ref[0]!='t' || ref[1]!='m' || ref[2]!='r' || ref[3]!='-') {
            return -1;
        }
        int value = 0;
        for (int i = 4; i < (int)ref.length(); i++) {
            if (ref[i] < '0' || ref[i] > '9' || value > 999999) { return -1; }
            value = value * 10 + (ref[i] - '0');
        }
        return value;
    }
    string statusName(int status) {
        if (status == 1) { return "Pending"; }
        if (status == 2) { return "Under Review"; }
        if (status == 3) { return "Contacted"; }
        return "Closed";
    }

    // ---------------- TEXT FILES ----------------
    void saveProducts() {
        ofstream file("data/products.txt");
        if (!file) { cout << "Cannot save products. Open the project folder first.\n"; return; }
        ProductNode *p = products.head;
        while (p != NULL) {
            file << p->data.id << '\n' << p->data.name << '\n'
                 << p->data.category << '\n' << p->data.description << '\n'
                 << p->data.active << '\n';
            p = p->next;
        }
    }
    void saveRequests() {
        ofstream file("data/requests.txt");
        if (!file) { cout << "Cannot save requests. Open the project folder first.\n"; return; }
        RequestNode *r = requests.head;
        while (r != NULL) {
            Request x = r->data;
            file << x.number << '\n' << x.type << '\n' << x.productId << '\n'
                 << x.productName << '\n' << x.customerName << '\n'
                 << x.phone << '\n' << x.details << '\n' << x.date << '\n'
                 << x.status << '\n';
            r = r->next;
        }
    }
    void sampleProducts() {
        Product samples[6] = {
            {101,"Microsoft 365","Productivity","Business email, Teams and shared documents.",true},
            {102,"Dynamics 365 Business Central","ERP","Accounting, sales and inventory software.",true},
            {103,"Dynamics 365 Sales","CRM","Manage leads and sales opportunities.",true},
            {104,"Azure Cloud Services","Cloud","Cloud hosting for business software.",true},
            {105,"Custom Software Development","Development","Software made for business requirements.",true},
            {106,"IT Consulting and Support","Consulting","IT advice, migrations and support.",true}
        };
        for (int i = 0; i < 6; i++) { products.add(samples[i]); }
        nextProductId = 107;
        saveProducts();
    }
    void loadProducts() {
        ifstream file("data/products.txt");
        if (!file) { sampleProducts(); return; }
        Product p;
        int active;
        while (file >> p.id) {
            file.ignore(10000, '\n');
            if (!getline(file,p.name) || !getline(file,p.category) ||
                !getline(file,p.description) || !(file >> active)) { break; }
            file.ignore(10000, '\n');
            p.active = (active == 1);
            products.add(p);
            if (p.id >= nextProductId) { nextProductId = p.id + 1; }
        }
    }
    void loadRequests() {
        ifstream file("data/requests.txt");
        if (!file) { saveRequests(); return; }
        Request r;
        while (file >> r.number >> r.type >> r.productId) {
            file.ignore(10000, '\n');
            if (!getline(file,r.productName) || !getline(file,r.customerName) ||
                !getline(file,r.phone) || !getline(file,r.details) ||
                !getline(file,r.date) || !(file >> r.status)) { break; }
            file.ignore(10000, '\n');
            requests.add(r);
            if (r.number >= nextRequestId) { nextRequestId = r.number + 1; }
        }
    }
    void rebuildTree() {
        tree.clear();
        ProductNode *p = products.head;
        while (p != NULL) {
            if (p->data.active) { tree.insert(p->data.name, p->data.id); }
            p = p->next;
        }
    }
    void rebuildQueue() {
        pending.clear();
        RequestNode *r = requests.head;
        while (r != NULL) {
            if (r->data.status == 1) { pending.enqueue(r->data.number); }
            r = r->next;
        }
    }

    // ---------------- CUSTOMER FUNCTIONS ----------------
    void showProduct(Product *p, bool remember) {
        if (p == NULL || !p->active) { cout << "Product not found.\n"; return; }
        cout << "\nID: " << p->id << "\nName: " << p->name
             << "\nCategory: " << p->category << "\nDetails: " << p->description << "\n";
        if (remember) { history.push(p->id); }
    }
    void browse() {
        cout << "\n--- CATALOGUE (BST IN-ORDER) ---\n";
        if (tree.root == NULL) { cout << "No products available.\n"; return; }
        tree.display(tree.root, products);
        int id = number("Product ID to view (0 to return): ", 0, 9999999);
        if (id != 0) { showProduct(products.find(id), true); }
    }
    void search() {
        string word = required("Enter product name or keyword: ");
        if (word == "") { return; }
        int id = tree.search(word); // Exact-name search uses the BST.
        if (id != -1) { cout << "Exact match found using BST.\n"; showProduct(products.find(id), true); return; }
        cout << "\nKeyword matches (Linked List):\n";
        int found = 0;
        ProductNode *p = products.head;
        while (p != NULL) {
            if (p->data.active && (contains(p->data.name, word) || contains(p->data.category, word))) {
                cout << "[" << p->data.id << "] " << p->data.name << "\n";
                found++;
            }
            p = p->next;
        }
        if (found == 0) { cout << "No results.\n"; return; }
        id = number("Product ID to view (0 to return): ", 0, 9999999);
        Product *selected = products.find(id);
        if (id != 0 && selected != NULL && selected->active &&
            (contains(selected->name,word) || contains(selected->category,word))) {
            showProduct(selected, true);
        }
    }
    void showHistory() {
        cout << "\n--- VIEWED PRODUCTS (STACK: LIFO) ---\n";
        StackNode *p = history.top;
        while (p != NULL) {
            Product *item = products.find(p->id);
            if (item != NULL) { cout << item->id << " - " << item->name << "\n"; }
            p = p->next;
        }
        if (history.top == NULL) { cout << "History is empty.\n"; return; }
        if (number("1. Previous product  0. Back: ", 0, 1) == 1) {
            if (history.top->next == NULL) { cout << "No previous product.\n"; return; }
            history.pop();
            showProduct(products.find(history.top->id), false);
        }
    }
    void sendRequest(Request r) {
        r.number = nextRequestId++;
        r.status = 1;
        requests.add(r);
        pending.enqueue(r.number);
        saveRequests();
        cout << "Request submitted! Reference ID: TMR-" << r.number << " | Pending\n";
    }
    void consultation() {
        cout << "\n--- CONSULTATION REQUEST ---\n";
        tree.display(tree.root, products);
        int id = number("Product ID (0 to return): ", 0, 9999999);
        if (id == 0) { return; }
        Product *p = products.find(id);
        if (p == NULL || !p->active) { cout << "Choose an active product.\n"; return; }
        Request r;
        r.type = 1; r.productId = id; r.productName = p->name;
        r.customerName = required("Your name: ");
        r.phone = required("Phone number: ");
        while (r.phone != "" && !validPhone(r.phone)) {
            cout << "Enter a valid phone number (7-15 digits).\n";
            r.phone = required("Phone number: ");
        }
        r.date = required("Preferred date (YYYY-MM-DD): ");
        while (r.date != "" && !validDate(r.date)) {
            cout << "Invalid date. Try again.\n";
            r.date = required("Preferred date (YYYY-MM-DD): ");
        }
        r.details = text("Question (optional): ");
        if (r.customerName != "" && r.phone != "" && r.date != "") { sendRequest(r); }
    }
    void customRequest() {
        cout << "\n--- SUBMIT CUSTOM REQUIREMENTS ---\n";
        cout << "Need software that is not in our product list?\n";
        cout << "For example, an inventory system for your shop.\n";
        cout << "Tell us what you need, and we will review your request.\n\n";
        Request r;
        r.type = 2; r.productId = 0; r.productName = "Custom Software Request";
        r.customerName = required("Your name: ");
        r.phone = required("Phone number: ");
        while (r.phone != "" && !validPhone(r.phone)) {
            cout << "Enter a valid phone number (7-15 digits).\n";
            r.phone = required("Phone number: ");
        }
        r.details = required("What should your software do? ");
        r.date = "";
        if (r.customerName != "" && r.phone != "" && r.details != "") { sendRequest(r); }
    }
    void printRequest(Request r, bool privateDetails) {
        cout << "TMR-" << r.number << " | ";
        if (r.type == 1) { cout << "Consultation"; }
        else { cout << "Custom Software"; }
        cout << " | " << statusName(r.status) << "\nRegarding: " << r.productName << "\n";
        if (privateDetails) {
            cout << "Customer: " << r.customerName << " | Phone: " << r.phone
                 << "\nDetails: " << r.details << "\n";
            if (r.date != "") { cout << "Preferred date: " << r.date << "\n"; }
        }
    }
    void track() {
        int id = refNumber(text("Enter reference (e.g. TMR-1001): "));
        Request *r = requests.find(id);
        if (r == NULL) { cout << "Request not found.\n"; return; }
        cout << "\n--- REQUEST STATUS ---\n";
        printRequest(*r, false); // Hide personal details from public tracking.
    }
    // Keep Search and recently viewed products inside Explore.
    void exploreMenu() {
        int choice;
        do {
            cout << "\n" << "\033[96m" << "PRODUCTS & SERVICES" << "\033[0m" << "\n";
            cout << "-------------------------------------------\n";
            cout << "[1] View All Products\n"
                 << "[2] Search Products\n"
                 << "[3] Recently Viewed Products (Stack)\n"
                 << "[0] Back to Main Menu\n";
            choice = number("Enter your choice: ", 0, 3);
            switch (choice) {
                case 1: { browse(); break; }
                case 2: { search(); break; }
                case 3: { showHistory(); break; }
                case 0: { break; }
            }
        } while (choice != 0);
    }

    // ---------------- ADMIN FUNCTIONS ----------------
    void allProducts() {
        cout << "\n--- ALL PRODUCTS (LINKED LIST) ---\n";
        ProductNode *p = products.head;
        while (p != NULL) {
            cout << "[" << p->data.id << "] " << p->data.name << " | ";
            if (p->data.active) { cout << "Active\n"; }
            else { cout << "Archived\n"; }
            p = p->next;
        }
    }
    bool usedName(string name, int exceptId) {
        ProductNode *p = products.head;
        while (p != NULL) {
            if (p->data.id != exceptId && lowerText(p->data.name) == lowerText(name)) { return true; }
            p = p->next;
        }
        return false;
    }
    void addProduct() {
        Product p;
        p.name = required("Name: ");
        if (p.name == "" || usedName(p.name, -1)) { cout << "Invalid or duplicate name.\n"; return; }
        p.category = required("Category: ");
        p.description = required("Description: ");
        if (p.category == "" || p.description == "") { return; }
        p.id = nextProductId++;
        p.active = true;
        products.add(p);
        rebuildTree(); saveProducts();
        cout << "Product added with ID " << p.id << ".\n";
    }
    void editProduct() {
        allProducts();
        int id = number("Product ID to edit (0 to return): ", 0, 9999999);
        Product *p = products.find(id);
        if (p == NULL) { cout << "Product not found.\n"; return; }
        cout << "Leave a field empty to keep its current value.\n";
        string name = text("New name: ");
        if (name != "" && usedName(name, id)) { cout << "Name already exists.\n"; return; }
        string category = text("New category: ");
        string description = text("New description: ");
        if (name != "") { p->name = name; }
        if (category != "") { p->category = category; }
        if (description != "") { p->description = description; }
        rebuildTree(); saveProducts();
        cout << "Product updated.\n";
    }
    void setProductActive(bool active) {
        allProducts();
        int id = number("Product ID (0 to return): ", 0, 9999999);
        Product *p = products.find(id);
        if (p == NULL) { cout << "Product not found.\n"; return; }
        p->active = active;
        rebuildTree(); saveProducts();
        if (active) { cout << "Product restored.\n"; }
        else { cout << "Product archived.\n"; }
    }
    void productMenu() {
        int choice;
        do {
            cout << "\n--- MANAGE PRODUCTS ---\n1. View all\n2. Add\n3. Edit\n"
                 << "4. Archive\n5. Restore\n0. Back\n";
            choice = number("Choose: ", 0, 5);
            switch (choice) {
                case 1: allProducts(); break;
                case 2: addProduct(); break;
                case 3: editProduct(); break;
                case 4: setProductActive(false); break;
                case 5: setProductActive(true); break;
            }
        } while (choice != 0);
    }
    void allRequests() {
        cout << "\n--- ALL REQUESTS ---\n";
        RequestNode *r = requests.head;
        if (r == NULL) { cout << "No requests yet.\n"; }
        while (r != NULL) {
            printRequest(r->data, true);
            cout << "------------------------\n";
            r = r->next;
        }
    }
    void processNext() {
        int id = pending.dequeue(); // FIFO removes the oldest pending request.
        if (id == -1) { cout << "Queue is empty.\n"; return; }
        Request *r = requests.find(id);
        if (r == NULL || r->status != 1) { rebuildQueue(); return; }
        r->status = 2;
        saveRequests();
        cout << "\n[QUEUE: FIFO] Oldest pending request processed:\n";
        printRequest(*r, true);
    }
    void updateStatus() {
        int id = refNumber(text("Reference ID: "));
        Request *r = requests.find(id);
        if (r == NULL) { cout << "Request not found.\n"; return; }
        printRequest(*r, true);
        cout << "1. Pending  2. Under Review  3. Contacted  4. Closed\n";
        r->status = number("New status: ", 1, 4);
        rebuildQueue(); saveRequests();
        cout << "Status changed to " << statusName(r->status) << ".\n";
    }
    void showQueue() {
        cout << "\n--- PENDING QUEUE (FRONT TO REAR) ---\n";
        QueueNode *q = pending.front;
        int place = 1;
        if (q == NULL) { cout << "Queue is empty.\n"; }
        while (q != NULL) {
            Request *r = requests.find(q->number);
            if (r != NULL) {
                cout << place << ". TMR-" << r->number << " - " << r->productName << "\n";
            }
            place++; q = q->next;
        }
    }
    void statistics() {
        int active = 0, archived = 0, meetings = 0, custom = 0, waiting = 0, closed = 0;
        ProductNode *p = products.head;
        while (p != NULL) {
            if (p->data.active) { active++; } else { archived++; }
            p = p->next;
        }
        RequestNode *r = requests.head;
        while (r != NULL) {
            if (r->data.type == 1) { meetings++; } else { custom++; }
            if (r->data.status == 1) { waiting++; }
            if (r->data.status == 4) { closed++; }
            r = r->next;
        }
        cout << "\n--- BASIC STATISTICS ---\nActive products: " << active
             << "\nArchived products: " << archived << "\nConsultations: " << meetings
             << "\nCustom requests: " << custom << "\nPending: " << waiting
             << "\nClosed: " << closed << "\n";
    }
    void adminMenu() {
        int choice;
        do {
            cout << "\n--- ADMIN MENU ---\n1. Manage products\n2. View requests\n"
                 << "3. Process next request (Queue)\n4. Update status\n"
                 << "5. View pending queue\n6. Statistics\n0. Logout\n";
            choice = number("Choose: ", 0, 6);
            switch (choice) {
                case 1: productMenu(); break;
                case 2: allRequests(); break;
                case 3: processNext(); break;
                case 4: updateStatus(); break;
                case 5: showQueue(); break;
                case 6: statistics(); break;
            }
        } while (choice != 0);
    }
    void adminLogin() {
        cout << "\n--- ADMINISTRATOR LOGIN ---\n";
        for (int attempt = 1; attempt <= 3; attempt++) {
            string user = text("Username: ");
            string password = text("Password: ");
            if (user == "admin" && password == "tmr123") {
                cout << "Login successful.\n";
                adminMenu(); return;
            }
            cout << "Wrong login. Remaining attempts: " << (3 - attempt) << "\n";
        }
    }

public:
    Application() { nextProductId = 101; nextRequestId = 1001; }
    void run() {
        loadProducts();
        loadRequests();
        rebuildTree();
        rebuildQueue();

        int choice;
        do {
            // The color codes only change text color in the VS Code terminal.
            cout << "\n\033[96mTMR CONSULTING\033[0m\n\n";
            cout << "TMR SOLUTIONS HUB\n";
            cout << "\033[90mBusiness Solutions & Customer Management System\033[0m\n";
            cout << "-------------------------------------------\n\n";
            cout << "\033[96mMAIN MENU\033[0m\n\n";
            cout << "[1] Explore Products & Services\n"
                 << "[2] Request a Meeting\n"
                 << "[3] Submit Custom Requirements\n"
                 << "[4] Track My Request\n"
                 << "[5] Employee / Admin Login\n\n"
                 << "[0] Exit System\n";
            cout << "-------------------------------------------\n";
            choice = number("Enter your choice: ", 0, 5);
            switch (choice) {
                case 1: { exploreMenu(); break; }
                case 2: { consultation(); break; }
                case 3: { customRequest(); break; }
                case 4: { track(); break; }
                case 5: { adminLogin(); break; }
                case 0: { break; }
            }
        } while (choice != 0);
        cout << "Goodbye!\n";
    }
};
#endif
