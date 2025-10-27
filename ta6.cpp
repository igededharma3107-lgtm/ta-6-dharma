#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

struct Node {
    long long nim; 
    string nama;
    Node* next;
};

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) table[i] = nullptr;
}

int hashFunction(long long nim) { 
    return (nim % SIZE + SIZE) % SIZE;
}

void insert(Node* table[], long long nim, string nama) {
    int index = hashFunction(nim);
    table[index] = new Node{nim, nama, table[index]};
}

Node* search(Node* table[], long long nim) {
    int index = hashFunction(nim);
    Node* cur = table[index];
    while (cur) {
        if (cur->nim == nim) return cur;
        cur = cur->next;
    }
    return nullptr;
}

void removeKey(Node* table[], long long nim) {
    int index = hashFunction(nim);
    Node* cur = table[index], *prev = nullptr;
    while (cur) {
        if (cur->nim == nim) {
            if (!prev) table[index] = cur->next;
            else prev->next = cur->next;
            delete cur;
            cout << "Data NIM " << nim << " berhasil dihapus.\n";
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    cout << "Data NIM " << nim << " tidak ditemukan.\n";
}

void display(Node* table[]) {
    cout << "\n=== Isi Hash Table Mahasiswa ===\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "[" << i << "] ";
        Node* tmp = table[i];
        while (tmp) {
            cout << "(" << tmp->nim << ", " << tmp->nama << ") -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    Node* table[SIZE];
    initTable(table);

    insert(table, 2455061004, "Wijaya");
    insert(table, 2455061005, "Wayan");
    insert(table, 2455061006, "Made");
    insert(table, 2455061007, "Gede");
    insert(table, 2455061008, "Putu");

    display(table);

    Node* hasil = search(table, 2455061006);
    if (hasil) cout << "\nCari NIM 2455061006: " << hasil->nama << endl;
    else cout << "\nData tidak ditemukan.\n";

    removeKey(table, 2455061005);
    display(table);
}
