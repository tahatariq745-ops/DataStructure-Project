#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name, category, description;
    bool active;
};

// type: 1 = Consultation, 2 = Custom Software
// status: 1 = Pending, 2 = Under Review, 3 = Contacted, 4 = Closed
struct Request {
    int number, type, productId, status;
    string productName, customerName, phone, details, date;
};

string lowerText(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = text[i] + ('a' - 'A');
        }
    }
    return text;
}

// 1. LINKED LIST: each node points to the next stored record.
struct ProductNode {
    Product data;
    ProductNode *next;
};
class ProductList {
public:
    ProductNode *head, *tail;
    ProductList() { head = NULL; tail = NULL; }
    ~ProductList() { clear(); }
    void add(Product p) {
        ProductNode *node = new ProductNode;
        node->data = p;
        node->next = NULL;
        if (head == NULL) { head = node; }
        else { tail->next = node; }
        tail = node;
    }
    Product *find(int id) {
        ProductNode *p = head;
        while (p != NULL) {
            if (p->data.id == id) { return &p->data; }
            p = p->next;
        }
        return NULL;
    }
    void clear() {
        while (head != NULL) {
            ProductNode *old = head;
            head = head->next;
            delete old;
        }
        tail = NULL;
    }
};

struct RequestNode {
    Request data;
    RequestNode *next;
};
class RequestList {
public:
    RequestNode *head, *tail;
    RequestList() { head = NULL; tail = NULL; }
    ~RequestList() { clear(); }
    void add(Request r) {
        RequestNode *node = new RequestNode;
        node->data = r;
        node->next = NULL;
        if (head == NULL) { head = node; }
        else { tail->next = node; }
        tail = node;
    }
    Request *find(int number) {
        RequestNode *r = head;
        while (r != NULL) {
            if (r->data.number == number) { return &r->data; }
            r = r->next;
        }
        return NULL;
    }
    void clear() {
        while (head != NULL) {
            RequestNode *old = head;
            head = head->next;
            delete old;
        }
        tail = NULL;
    }
};

// 2. BINARY SEARCH TREE: smaller names go left, larger names go right.
struct TreeNode {
    string name;
    int productId;
    TreeNode *left, *right;
};
class ProductBST {
public:
    TreeNode *root;
    ProductBST() { root = NULL; }
    ~ProductBST() { clear(); }
    void insert(string name, int id) {
        TreeNode *node = new TreeNode;
        node->name = lowerText(name);
        node->productId = id;
        node->left = NULL; node->right = NULL;
        if (root == NULL) { root = node; return; }
        TreeNode *p = root;
        while (true) {
            if (node->name == p->name) { delete node; return; }
            if (node->name < p->name) {
                if (p->left == NULL) { p->left = node; return; }
                p = p->left;
            } else {
                if (p->right == NULL) { p->right = node; return; }
                p = p->right;
            }
        }
    }
    int search(string name) {
        name = lowerText(name);
        TreeNode *p = root;
        while (p != NULL) {
            if (name == p->name) { return p->productId; }
            if (name < p->name) { p = p->left; }
            else { p = p->right; }
        }
        return -1;
    }
    // In-order traversal (left, root, right) sorts products by name.
    void display(TreeNode *p, ProductList &products) {
        if (p == NULL) { return; }
        display(p->left, products);
        Product *item = products.find(p->productId);
        if (item != NULL && item->active) {
            cout << "[" << item->id << "] " << item->name
                 << " | " << item->category << "\n";
        }
        display(p->right, products);
    }
    void removeNodes(TreeNode *p) {
        if (p == NULL) { return; }
        removeNodes(p->left);
        removeNodes(p->right);
        delete p;
    }
    void clear() { removeNodes(root); root = NULL; }
};

// 3. QUEUE: enqueue at the rear and dequeue from the front (FIFO).
struct QueueNode {
    int number;
    QueueNode *next;
};
class PendingQueue {
public:
    QueueNode *front, *rear;
    PendingQueue() { front = NULL; rear = NULL; }
    ~PendingQueue() { clear(); }
    void enqueue(int number) {
        QueueNode *node = new QueueNode;
        node->number = number; node->next = NULL;
        if (front == NULL) { front = node; }
        else { rear->next = node; }
        rear = node;
    }
    int dequeue() {
        if (front == NULL) { return -1; }
        QueueNode *old = front;
        int number = old->number;
        front = front->next;
        if (front == NULL) { rear = NULL; }
        delete old;
        return number;
    }
    void clear() {
        while (front != NULL) { dequeue(); }
    }
};

// 4. STACK: the last viewed product is the first one removed (LIFO).
struct StackNode {
    int id;
    StackNode *next;
};
class ProductStack {
public:
    StackNode *top;
    ProductStack() { top = NULL; }
    ~ProductStack() { clear(); }
    void push(int id) {
        StackNode *node = new StackNode;
        node->id = id; node->next = top;
        top = node;
    }
    int pop() {
        if (top == NULL) { return -1; }
        StackNode *old = top;
        int id = old->id;
        top = top->next;
        delete old;
        return id;
    }
    void clear() {
        while (top != NULL) { pop(); }
    }
};
#endif
