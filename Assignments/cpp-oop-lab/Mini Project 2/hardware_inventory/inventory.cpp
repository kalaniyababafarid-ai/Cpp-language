#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class Item {
private:
    string name;
    string category;
    double price;
    int quantity;

public:
    Item() : name(""), category(""), price(0.0), quantity(0) {}

    Item(const string& name, const string& category, double price, int quantity)
        : name(name), category(category), price(price), quantity(quantity) {}

    // Getters
    string get_name() const { return name; }
    string get_category() const { return category; }
    double get_price() const { return price; }
    int get_quantity() const { return quantity; }

    // Setters
    void set_name(const string& new_name) { name = new_name; }
    void set_category(const string& new_category) { category = new_category; }
    void set_price(double new_price) { price = new_price; }
    void set_quantity(int new_quantity) { quantity = new_quantity; }
};

class Inventory {
private:
    static const int MAX_ITEMS = 50;
    Item items[MAX_ITEMS];
    int count;

public:
    Inventory() : count(0) {}

    // Getters
    int get_count() const { return count; }
    Item get_item(int index) const {
        if (index >= 0 && index < count) {
            return items[index];
        }
        return Item();
    }

    // Setters
    void set_count(int new_count) {
        if (new_count >= 0 && new_count <= MAX_ITEMS) {
            count = new_count;
        }
    }

    void set_item(int index, const Item& item) {
        if (index >= 0 && index < count) {
            items[index] = item;
        }
    }

    void add_item(const string& name, const string& category, double price, int quantity) {
        if (count >= MAX_ITEMS) {
            cout << "Inventory full\n";
            return;
        }
        items[count].set_name(name);
        items[count].set_category(category);
        items[count].set_price(price);
        items[count].set_quantity(quantity);
        count++;
        cout << "Item added: " << name << "\n";
    }

    void list_items() const {
        if (count == 0) {
            cout << "Inventory is empty.\n";
            return;
        }

        cout << "\n" << left
             << setw(16) << "Name"
             << setw(16) << "Category"
             << setw(16) << "Price (₹)"
             << "Quantity\n";
        cout << string(56, '-') << "\n";

        for (int i = 0; i < count; i++) {
            cout << left
                 << setw(16) << items[i].get_name()
                 << setw(16) << items[i].get_category()
                 << setw(14) << fixed << setprecision(2) << items[i].get_price()
                 << items[i].get_quantity() << "\n";
        }
        cout << "\n";
    }

    void edit_item(const string& name, double new_price, int new_quantity) {
        for (int i = 0; i < count; i++) {
            if (items[i].get_name() == name) {
                items[i].set_price(new_price);
                items[i].set_quantity(new_quantity);
                cout << "Item updated: " << name << "\n";
                return;
            }
        }
        cout << "Not found\n";
    }

    void delete_item(const string& name) {
        for (int i = 0; i < count; i++) {
            if (items[i].get_name() == name) {
                for (int j = i; j < count - 1; j++) {
                    items[j] = items[j + 1];
                }
                count--;
                cout << "Item deleted: " << name << "\n";
                return;
            }
        }
        cout << "Not found\n";
    }

    void low_stock_report() const {
        if (count == 0) {
            cout << "Inventory is empty.\n";
            cout << "Total stock value: ₹0.00\n";
            return;
        }

        bool found_low = false;
        double total_value = 0.0;

        cout << "\n--- Low Stock Report (Quantity < 10) ---\n";
        for (int i = 0; i < count; i++) {
            total_value += items[i].get_price() * items[i].get_quantity();
            if (items[i].get_quantity() < 10) {
                cout << "- " << items[i].get_name()
                     << " (" << items[i].get_category() << ")"
                     << " | Price: ₹" << fixed << setprecision(2) << items[i].get_price()
                     << " | Quantity: " << items[i].get_quantity() << "\n";
                found_low = true;
            }
        }

        if (!found_low) {
            cout << "No low-stock items.\n";
        }

        cout << "Total stock value: ₹" << fixed << setprecision(2) << total_value << "\n\n";
    }

    void save(const string& filename = "inventory.txt") const {
        ofstream out(filename);
        if (!out) {
            cout << "Error: Could not save to " << filename << "\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            out << items[i].get_name() << ' '
                << items[i].get_category() << ' '
                << items[i].get_price() << ' '
                << items[i].get_quantity() << '\n';
        }
        cout << "Inventory saved to " << filename << "\n";
    }

    void load(const string& filename = "inventory.txt") {
        ifstream in(filename);
        if (!in) {
            // File does not exist yet; start with an empty inventory.
            count = 0;
            return;
        }

        count = 0;
        string name, category;
        double price;
        int quantity;

        while (in >> name >> category >> price >> quantity) {
            if (count >= MAX_ITEMS) {
                cout << "Inventory full\n";
                break;
            }
            items[count].set_name(name);
            items[count].set_category(category);
            items[count].set_price(price);
            items[count].set_quantity(quantity);
            count++;
        }
    }
};

void clear_input() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    Inventory inventory;
    inventory.load("inventory.txt");

    int choice = 0;
    do {
        cout << "\n=== Hardware Inventory Menu ===\n"
             << "1. Add\n"
             << "2. List\n"
             << "3. Edit\n"
             << "4. Delete\n"
             << "5. Low stock report\n"
             << "6. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number between 1 and 6.\n";
            clear_input();
            continue;
        }

        switch (choice) {
            case 1: {
                string name, category;
                double price;
                int quantity;

                cout << "Enter item name (one word): ";
                cin >> name;
                cout << "Enter category (one word): ";
                cin >> category;
                cout << "Enter price (₹): ";
                while (!(cin >> price) || price < 0) {
                    cout << "Invalid price. Enter a non-negative number: ";
                    clear_input();
                }
                cout << "Enter quantity: ";
                while (!(cin >> quantity) || quantity < 0) {
                    cout << "Invalid quantity. Enter a non-negative integer: ";
                    clear_input();
                }

                inventory.add_item(name, category, price, quantity);
                break;
            }
            case 2:
                inventory.list_items();
                break;
            case 3: {
                string name;
                double new_price;
                int new_quantity;

                cout << "Enter item name to edit: ";
                cin >> name;
                cout << "Enter new price (₹): ";
                while (!(cin >> new_price) || new_price < 0) {
                    cout << "Invalid price. Enter a non-negative number: ";
                    clear_input();
                }
                cout << "Enter new quantity: ";
                while (!(cin >> new_quantity) || new_quantity < 0) {
                    cout << "Invalid quantity. Enter a non-negative integer: ";
                    clear_input();
                }

                inventory.edit_item(name, new_price, new_quantity);
                break;
            }
            case 4: {
                string name;
                cout << "Enter item name to delete: ";
                cin >> name;
                inventory.delete_item(name);
                break;
            }
            case 5:
                inventory.low_stock_report();
                break;
            case 6:
                inventory.save("inventory.txt");
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 6.\n";
                break;
        }
    } while (choice != 6);

    return 0;
}
