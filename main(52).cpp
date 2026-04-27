#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

struct Employee {
    string lastName;
    string position;
    int yearJoined;
    double salary;
};

struct Node {
    Employee data;
    Node* next;
};

void showMenu();
void addEmployee(Node*& head);
void displayAll(Node* head);
void searchByLastName(Node* head);
void deleteEmployee(Node*& head);
void editEmployee(Node* head);
void sortList(Node*& head, int criteria);
void saveToFile(Node* head);
void loadFromFile(Node*& head);
void clearList(Node*& head);

int getInt() {
    int value;
    while (!(cin >> value)) {
        cout << "Pomylka! Vvedit chyslo: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return value;
}

int main() {
    Node* head = nullptr;
    int choice;

    do {
        showMenu();
        choice = getInt();
        switch (choice) {
            case 1: addEmployee(head); break;
            case 2: deleteEmployee(head); break;
            case 3: editEmployee(head); break;
            case 4: displayAll(head); break;
            case 5: searchByLastName(head); break;
            case 6: {
                cout << "1 - Prizvyshche, 2 - Oklad, 3 - Rik: ";
                sortList(head, getInt());
                break;
            }
            case 7: saveToFile(head); break;
            case 8: loadFromFile(head); break;
            case 0: clearList(head); break;
            default: cout << "Nevirnyi vybir!\n";
        }
    } while (choice != 0);

    return 0;
}

void showMenu() {
    cout << "\n--- MENU (SPYSOK) ---\n"
         << "1. Dodaty sluzhbovtsia\n2. Vyluchyty sluzhbovtsia\n3. Redahuvaty\n"
         << "4. Perehliad usikh\n5. Poshuk za prizvyshchem\n6. Sortuvannia\n"
         << "7. Zberehty u fajl\n8. Zavantazhyty z fajlu\n0. Vykhid\n"
         << "Vash vybir: ";
}

void addEmployee(Node*& head) {
    Node* newNode = new Node;
    cout << "Prizvyshche ta initsialy: "; cin.ignore(); getline(cin, newNode->data.lastName);
    cout << "Posada: "; getline(cin, newNode->data.position);
    cout << "Rik pryjomu: "; newNode->data.yearJoined = getInt();
    cout << "Oklad: "; cin >> newNode->data.salary;
    newNode->next = head;
    head = newNode;
}

void displayAll(Node* head) {
    if (!head) { cout << "Spysok porozhnii.\n"; return; }
    while (head) {
        cout << head->data.lastName << " | " << head->data.position 
             << " | Rik: " << head->data.yearJoined << " | Oklad: " << head->data.salary << endl;
        head = head->next;
    }
}

void searchByLastName(Node* head) {
    string name;
    cout << "Vvedit prizvyshche dlia poshuku: "; cin.ignore(); getline(cin, name);
    bool found = false;
    while (head) {
        if (head->data.lastName == name) {
            cout << "Znajdeno: " << head->data.position << ", Oklad: " << head->data.salary << endl;
            found = true;
        }
        head = head->next;
    }
    if (!found) cout << "Sluzhbovtsia ne znajdeno.\n";
}

void deleteEmployee(Node*& head) {
    if (!head) return;
    string name;
    cout << "Prizvyshche dlia vydalennia: "; cin.ignore(); getline(cin, name);
    Node *curr = head, *prev = nullptr;
    while (curr && curr->data.lastName != name) {
        prev = curr;
        curr = curr->next;
    }
    if (curr) {
        if (prev) prev->next = curr->next;
        else head = curr->next;
        delete curr;
        cout << "Vydaleno.\n";
    } else cout << "Ne znajdeno.\n";
}

void editEmployee(Node* head) {
    string name;
    cout << "Prizvyshche dlia redahuvannia: "; cin.ignore(); getline(cin, name);
    while (head) {
        if (head->data.lastName == name) {
            cout << "Nova posada: "; getline(cin, head->data.position);
            cout << "Novyi oklad: "; cin >> head->data.salary;
            return;
        }
        head = head->next;
    }
    cout << "Ne znajdeno.\n";
}

void sortList(Node*& head, int criteria) {
    if (!head || !head->next) return;
    for (Node* i = head; i->next != nullptr; i = i->next) {
        for (Node* j = head; j->next != nullptr; j = j->next) {
            bool condition = false;
            if (criteria == 1) condition = j->data.lastName > j->next->data.lastName;
            else if (criteria == 2) condition = j->data.salary > j->next->data.salary;
            else condition = j->data.yearJoined > j->next->data.yearJoined;
            if (condition) swap(j->data, j->next->data);
        }
    }
    cout << "Vidsovtovano.\n";
}

void saveToFile(Node* head) {
    string filename;
    cout << "Imia fajlu: "; cin >> filename;
    ofstream out(filename);
    while (head) {
        out << head->data.lastName << "\n" << head->data.position << "\n" 
            << head->data.yearJoined << " " << head->data.salary << "\n";
        head = head->next;
    }
    out.close();
}

void loadFromFile(Node*& head) {
    string filename;
    cout << "Imia fajlu: "; cin >> filename;
    ifstream in(filename);
    if (!in) { cout << "Pomylka fajlu!\n"; return; }
    clearList(head);
    Employee temp;
    while (getline(in, temp.lastName) && getline(in, temp.position) && (in >> temp.yearJoined >> temp.salary)) {
        in.ignore();
        Node* newNode = new Node{temp, head};
        head = newNode;
    }
}

void clearList(Node*& head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
