#include <iostream>
using namespace std;

struct Product {
    int id;          // Product ID
    string name;     // Product Name
    float price;     // Product Price
    bool deleted;    // Mark deleted entries
    bool empty;      // Mark empty slots
};

class HashTable {
    Product* table;
    int size;

public:
    HashTable(int s) {
        size = s;
        table = new Product[size];
        for (int i = 0; i < size; i++) {
            table[i].deleted = false;
            table[i].empty = true;
        }
    }

    int hashFunction(int key) {
        return key % size;
    }

    void insert(int id, string name, float price) {
        int index = hashFunction(id);
        int start = index;

        do {
            if (table[index].empty || table[index].deleted) {
                table[index].id = id;
                table[index].name = name;
                table[index].price = price;
                table[index].empty = false;
                table[index].deleted = false;
				return;
            }
            index = (index + 1) % size;
        } while (index != start);

        cout << "Full!\n";
    }

    void deleteProduct(int id) {
        int index = hashFunction(id);
        int start = index;

        do {
            if (table[index].empty && !table[index].deleted) {
                cout << " not found!\n";
                return;
            }
            if (!table[index].empty && table[index].id == id) {
                table[index].empty = true;
                table[index].deleted = true;
                cout << "deleted\n";
                return;
            }
            index = (index + 1) % size;
        } while (index != start);

        cout << "not found!\n";
    }

    void search(int id) {
        int index = hashFunction(id);
        int start = index;

        do {
            if (table[index].empty && !table[index].deleted) {
                cout << "not found!\n";
                return;
            }
            if (!table[index].empty && table[index].id == id) {
                cout << "\nFound:\n";
                cout << "ID: " << table[index].id << endl;
                cout << "Name: " << table[index].name << endl;
                cout << "Price: " << table[index].price << endl;
                return;
            }
            index = (index + 1) % size;
        } while (index != start);

        cout << "not found!\n";
    }

    void display() {
        for (int i = 0; i < size; i++) {
            cout << i << ": ";
            if (!table[i].empty) {
                cout << "[ID: " << table[i].id
                     << ", Name: " << table[i].name
                     << ", Price: " << table[i].price << "]";
            } else {
                cout << "(empty)";
            }
            cout << endl;
        }
    }
};

int main() {
    int n;
    cout << "Enter size of hash table: ";
    cin >> n;

    HashTable ht(n);
    int choice;
    do {
        cout << "\n1. Add Product\n"
             << "2. Delete Product\n"
             << "3. Display All Products\n"
             << "4. Search Product\n"
             << "0. Exit\n"
             << "Enter choice: ";
        cin >> choice;

        int id;
        string name;
        float price;

        switch (choice) {
            case 1:
                cout << "Enter Product ID, Name, and Price: ";
                cin >> id >> name >> price;
                ht.insert(id, name, price);
                break;

            case 2:
                cout << "Enter Product ID to delete: ";
                cin >> id;
                ht.deleteProduct(id);
                break;

            case 3:
                ht.display();
                break;

            case 4:
                cout << "Enter Product ID to search: ";
                cin >> id;
                ht.search(id);
                break;

            case 0:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}

