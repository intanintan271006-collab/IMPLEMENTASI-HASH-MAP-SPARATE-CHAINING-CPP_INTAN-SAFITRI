#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

struct Node {
    string name;
    string phone;
    Node* next;
};

int hashFunction(string name) {
    int hash = 0;
    for (char c : name)
        hash = (hash + c) % SIZE;
    return hash;
}

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++)
        table[i] = nullptr;
}

void insert(Node* table[], string name, string phone) {
    int index = hashFunction(name);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->name == name) {
            cur->phone = phone;
            return;
        }
        cur = cur->next;
    }
    Node* baru = new Node{name, phone, table[index]};
    table[index] = baru;
}

Node* search(Node* table[], string name) {
    int index = hashFunction(name);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->name == name) return cur;
        cur = cur->next;
    }
    return nullptr;
}

void removeContact(Node* table[], string name) {
    int index = hashFunction(name);
    Node *cur = table[index], *prev = nullptr;
    while (cur != nullptr) {
        if (cur->name == name) {
            if (prev == nullptr) table[index] = cur->next;
            else prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void display(Node* table[]) {
    cout << "\nDaftar Kontak Ponsel:\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "[" << i << "] ";
        Node* tmp = table[i];
        while (tmp != nullptr) {
            cout << "(" << tmp->name << ": " << tmp->phone << ") -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    Node* kontak[SIZE];
    initTable(kontak);

    insert(kontak, "Intan", "081234567890");
    insert(kontak, "Rina", "082345678901");
    insert(kontak, "Budi", "083456789012");
    insert(kontak, "Doni", "084567890123");

    cout << "=== Kontak di Ponsel ===\n";
    display(kontak);

    Node* hasil = search(kontak, "Rina");
    if (hasil) cout << "\nKontak ditemukan: " << hasil->name << " - " << hasil->phone << endl;
    else cout << "\nKontak tidak ditemukan.\n";

    removeContact(kontak, "Budi");
    cout << "\nSetelah menghapus kontak Budi:\n";
    display(kontak);

    return 0;
}
