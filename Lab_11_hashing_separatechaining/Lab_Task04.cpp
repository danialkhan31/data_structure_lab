
#include <iostream>
#include <string>
using namespace std;

class Patient
{
public:
    int id;
    string name;
    int age;
    string doctor;

    Patient()
    {
        id = 0;
        name = "Not Provided";
        age = 0;
        doctor = "Not Provided";
    }
};

class Node
{
public:
    Patient data;
    Node* next;

    Node(Patient p)
    {
        data = p;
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

    void insert(Patient p)
    {
        int index = hashFunction(p.id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->data.id == p.id)
            {
                cout << "Patient already exists!\n";
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(p);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Patient inserted successfully!\n";
    }

    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->data.id == id)
            {
                cout << "\nPatient Found!\n";
                cout << "Patient ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Age: " << temp->data.age << endl;
                cout << "Assigned Doctor: " << temp->data.doctor << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    void deletePatient(int id)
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
                cout << "Patient deleted successfully!\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << "Patient not found!\n";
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

                cout << "Enter new age: ";
                cin >> temp->data.age;
                cin.ignore();

                cout << "Enter assigned doctor's name: ";
                getline(cin, temp->data.doctor);

                cout << "Patient updated successfully!\n";
                return;
            }
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    void display()
    {
        cout << "\n===== PATIENT HASH TABLE =====\n";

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
        cout << "\n===== ALL PATIENTS =====\n";

        for (int i = 0; i < SIZE; i++)
        {
            Node* temp = table[i];

            while (temp != NULL)
            {
                cout << "\nPatient ID: " << temp->data.id;
                cout << "\nName: " << temp->data.name;
                cout << "\nAge: " << temp->data.age;
                cout << "\nAssigned Doctor: " << temp->data.doctor << endl;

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

    int ids[] = {401, 411, 421, 402, 412, 422, 403};

    for (int i = 0; i < 7; i++)
    {
        Patient p;
        p.id = ids[i];
        ht.insert(p);
    }

    ht.display();

    int choice, id;

    do
    {
        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";
        cout << "1. Insert Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Delete Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Display All Patients\n";
        cout << "6. Display Hash Table\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
        {
            Patient p;

            cout << "Enter Patient ID: ";
            cin >> p.id;
            cin.ignore();

            cout << "Enter Name: ";
            getline(cin, p.name);

            cout << "Enter Age: ";
            cin >> p.age;
            cin.ignore();

            cout << "Enter Assigned Doctor: ";
            getline(cin, p.doctor);

            ht.insert(p);
            ht.display();
            break;
        }

        case 2:
            cout << "Enter Patient ID: ";
            cin >> id;
            cin.ignore();
            ht.search(id);
            ht.display();
            break;

        case 3:
            cout << "Enter Patient ID: ";
            cin >> id;
            cin.ignore();
            ht.deletePatient(id);
            ht.display();
            break;

        case 4:
            cout << "Enter Patient ID: ";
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
