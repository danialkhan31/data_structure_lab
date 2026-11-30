#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Task 2: Library Book Management System

class Book {
public:
    int id;
    string name;
    string info;
    bool occupied;

    Book() {
        id = -1;
        name = "";
        info = "";
        occupied = false;
    }
};

class HashTable {
private:
    Book table[10];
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
             << setw(18) << "Book ID"
             << setw(25) << "Book Title"
             << setw(25) << "Author Name" << endl;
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

    ht.insert(301, "Data Structures", "Mark Allen");
    ht.insert(311, "C++ Programming", "Bjarne");
    ht.insert(321, "Database Systems", "Elmasri");
    ht.insert(305, "Computer Networks", "Tanenbaum");
    ht.insert(315, "Operating Systems", "Galvin");
    ht.insert(308, "Artificial Intelligence", "Russell");

    cout << "Task 2: Library Book Management System" << endl << endl;
    ht.display();

    return 0;
}