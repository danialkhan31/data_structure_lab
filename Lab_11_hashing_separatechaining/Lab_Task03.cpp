
#include <iostream>
#include <string>
using namespace std;

class Employee
{
public:
    int id;
    string name;
    string department;
    float salary;

    Employee()
    {
        id = 0;
        name = "Not Provided";
        department = "Not Provided";
        salary = 0;
    }
};

class Node
{
public:
    Employee data;
    Node* next;

    Node(Employee e)
    {
        data = e;
        next = NULL;
    }
};

class HashTable
{
private:
    static const int SIZE = 10;
    Node* table[SIZE];

    int hashFunction(int id)
    {
        return id % SIZE;
    }

public:
    HashTable()
    {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(Employee e)
    {
        int index = hashFunction(e.id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->data.id == e.id)
            {
                cout << "Employee already exists!\n";
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(e);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Employee inserted successfully!\n";
    }

    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->data.id == id)
            {
                cout << "\nEmployee Found!\n";
                cout << "ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Department: " << temp->data.department << endl;
                cout << "Salary: " << temp->data.salary << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void deleteEmployee(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];
        Node* previous = NULL;

        while (temp != NULL)
        {
            if (temp->data.id == id)
            {
                if (previous == NULL)
                    table[index] = temp->next;
                else
                    previous->next = temp->next;

                delete temp;
                cout << "Employee deleted successfully!\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void update(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->data.id == id)
            {
                cout << "Enter new name: ";
                getline(cin, temp->data.name);

                cout << "Enter new department: ";
                getline(cin, temp->data.department);

                cout << "Enter new salary: ";
                cin >> temp->data.salary;
                cin.ignore();

                cout << "Employee updated successfully!\n";
                return;
            }
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void display()
    {
        cout << "\n===== EMPLOYEE HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++)
        {
            Node* temp = table[i];

            cout << "Index " << i << ": ";

            while (temp != NULL)
            {
                cout << temp->data.id << " -> ";
                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    void displayAll()
    {
        cout << "\n===== ALL EMPLOYEES =====\n";

        for (int i = 0; i < SIZE; i++)
        {
            Node* temp = table[i];

            while (temp != NULL)
            {
                cout << "\nEmployee ID: " << temp->data.id;
                cout << "\nName: " << temp->data.name;
                cout << "\nDepartment: " << temp->data.department;
                cout << "\nSalary: " << temp->data.salary << endl;

                temp = temp->next;
            }
        }
    }

    ~HashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            Node* temp = table[i];

            while (temp != NULL)
            {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }

            table[i] = NULL;
        }
    }
};

int main()
{
    HashTable ht;

    int ids[] = {301, 311, 321, 302, 312, 322};

    for (int i = 0; i < 6; i++)
    {
        Employee e;
        e.id = ids[i];
        ht.insert(e);
    }

    ht.display();

    int choice, id;

    do
    {
        cout << "\n===== EMPLOYEE MANAGEMENT SYSTEM =====\n";
        cout << "1. Insert Employee\n";
        cout << "2. Search Employee\n";
        cout << "3. Delete Employee\n";
        cout << "4. Update Employee\n";
        cout << "5. Display All Employees\n";
        cout << "6. Display Hash Table\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
        {
            Employee e;

            cout << "Enter Employee ID: ";
            cin >> e.id;
            cin.ignore();

            cout << "Enter Name: ";
            getline(cin, e.name);

            cout << "Enter Department: ";
            getline(cin, e.department);

            cout << "Enter Salary: ";
            cin >> e.salary;
            cin.ignore();

            ht.insert(e);
            ht.display();
            break;
        }

        case 2:
            cout << "Enter Employee ID: ";
            cin >> id;
            cin.ignore();
            ht.search(id);
            ht.display();
            break;

        case 3:
            cout << "Enter Employee ID: ";
            cin >> id;
            cin.ignore();
            ht.deleteEmployee(id);
            ht.display();
            break;

        case 4:
            cout << "Enter Employee ID: ";
            cin >> id;
            cin.ignore();
            ht.update(id);
            ht.display();
            break;

        case 5:
            ht.displayAll();
            ht.display();
            break;

        case 6:
            ht.display();
            break;

        case 0:
            cout << "Program terminated.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
