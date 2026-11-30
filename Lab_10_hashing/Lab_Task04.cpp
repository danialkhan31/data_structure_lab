#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Task 4: Online Shopping Order Management System

class Order {
public:
    int id;
    string name;
    string info;
    bool occupied;

    Order() {
        id = -1;
        name = "";
        info = "";
        occupied = false;
    }
};

class HashTable {
private:
    Order table[10];
    int size;

public:
    HashTable() {
        size = 10;
    }

    int hashFunction(int id) {
        return id % size;
    }

    void insert(int id, string name, string info) {
        int index = hashFunction(id);
        int start = index;

        // Linear probing
        while (table[index].occupied) {
            index = (index + 1) % size;
            if (index == start) {
                cout << "Table is full!" << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].info = info;
        table[index].occupied = true;
    }

    void display() {
        cout << left << setw(8) << "Index"
             << setw(18) << "Order ID"
             << setw(25) << "Customer Name"
             << setw(25) << "Product Name" << endl;
        cout << string(76, '-') << endl;

        for (int i = 0; i < size; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(18) << table[i].id
                     << setw(25) << table[i].name
                     << setw(25) << table[i].info << endl;
            } else {
                cout << setw(18) << "---"
                     << setw(25) << "---"
                     << setw(25) << "---" << endl;
            }
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(501, "Ali", "Laptop");
    ht.insert(511, "Ahmed", "Mobile");
    ht.insert(521, "Sara", "Headphones");
    ht.insert(506, "Bilal", "Keyboard");
    ht.insert(516, "Ayesha", "Mouse");
    ht.insert(526, "Hassan", "Monitor");
    ht.insert(508, "Fatima", "Printer");
    ht.insert(518, "Usman", "Tablet");

    cout << "Task 4: Online Shopping Order Management System" << endl << endl;
    ht.display();

    return 0;
}