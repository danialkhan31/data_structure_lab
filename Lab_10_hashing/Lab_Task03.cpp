#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Task 3: University Course Registration System

class Registration {
public:
    int id;
    string name;
    string info;
    bool occupied;

    Registration() {
        id = -1;
        name = "";
        info = "";
        occupied = false;
    }
};

class HashTable {
private:
    Registration table[10];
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
             << setw(18) << "Registration ID"
             << setw(25) << "Student Name"
             << setw(25) << "Course Code" << endl;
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

    ht.insert(401, "Usman", "CS101");
    ht.insert(411, "Fatima", "AI201");
    ht.insert(421, "Hamza", "SE301");
    ht.insert(406, "Zain", "CS102");
    ht.insert(416, "Maryam", "AI202");
    ht.insert(426, "Hassan", "SE302");
    ht.insert(408, "Ayesha", "CS103");

    cout << "Task 3: University Course Registration System" << endl << endl;
    ht.display();

    return 0;
}