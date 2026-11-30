#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Task 1: Hospital Patient Registration System

class Patient {
public:
    int id;
    string name;
    string info;
    bool occupied;

    Patient() {
        id = -1;
        name = "";
        info = "";
        occupied = false;
    }
};

class HashTable {
private:
    Patient table[10];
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
             << setw(18) << "Patient ID"
             << setw(25) << "Patient Name"
             << setw(25) << "Disease" << endl;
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

    ht.insert(201, "Ahmed", "Fever");
    ht.insert(211, "Sara", "Flu");
    ht.insert(221, "Ali", "Diabetes");
    ht.insert(205, "Hassan", "Allergy");
    ht.insert(215, "Ayesha", "Asthma");
    ht.insert(208, "Bilal", "Fever");

    cout << "Task 1: Hospital Patient Registration System" << endl << endl;
    ht.display();

    return 0;
}