#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

class Flat {
public:
    int flat_no;
    std::string owner;
    double due;

    void show() const;
    void pay_due(double amount);
    void add_fine(double amount);
};

void Flat::show() const {
    std::cout << "Flat " << std::setw(3) << flat_no
              << " | Owner: " << std::left << std::setw(14) << owner << std::right
              << " | Due: " << std::fixed << std::setprecision(2) << due << '\n';
}

void Flat::pay_due(double amount) {
    if (amount <= 0) {
        std::cout << "Payment amount must be positive.\n";
        return;
    }
    due -= amount;
    if (due < 0) {
        due = 0;
    }
}

void Flat::add_fine(double amount) {
    if (amount <= 0) {
        std::cout << "Fine amount must be positive.\n";
        return;
    }
    due += amount;
}

void print_register(const Flat flats[], int count) {
    double total_due = 0.0;
    for (int i = 0; i < count; ++i) {
        flats[i].show();
        total_due += flats[i].due;
    }
    std::cout << "Total Outstanding Due: " << std::fixed << std::setprecision(2) << total_due << '\n';
}

int main() {
    // Task 1: Create one Flat object, set its members, and call show().
    std::cout << "--- Task 1: Single Flat ---\n";
    Flat sample;
    sample.flat_no = 100;
    sample.owner = "Aarav Sharma";
    sample.due = 1200.0;
    sample.show();

    // Task 2: Test pay_due and add_fine on the flat with due 1200.
    std::cout << "\n--- Task 2: Member Function Tests ---\n";
    std::cout << "Pay 500 -> ";
    sample.pay_due(500.0);
    sample.show();

    std::cout << "Pay 5000 -> ";
    sample.pay_due(5000.0);
    sample.show();

    std::cout << "Add fine 200 -> ";
    sample.add_fine(200.0);
    sample.show();

    // Task 3: Array of 5 Flat objects with dues between 500 and 3000.
    std::cout << "\n--- Task 3: Society Register (Initial) ---\n";
    const int NUM_FLATS = 5;
    int flat_nos[NUM_FLATS] = {101, 102, 103, 104, 105};
    std::string owners[NUM_FLATS] = {
        "Meera Patel",
        "Rohan Verma",
        "Priya Nair",
        "Kabir Joshi",
        "Ananya Rao"
    };
    double dues[NUM_FLATS] = {1200.0, 850.0, 2400.0, 500.0, 3000.0};

    Flat flats[NUM_FLATS];
    for (int i = 0; i < NUM_FLATS; ++i) {
        flats[i].flat_no = flat_nos[i];
        flats[i].owner = owners[i];
        flats[i].due = dues[i];
    }

    print_register(flats, NUM_FLATS);

    // Task 4: Interactive menu loop (modifies dues only via member functions).
    std::cout << "\n--- Task 4: Society Register Menu ---\n";
    while (true) {
        int target_flat = 0;
        std::cout << "\nEnter flat number (0 to exit): ";
        if (!(std::cin >> target_flat)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (target_flat == 0) {
            break;
        }

        int index = -1;
        for (int i = 0; i < NUM_FLATS; ++i) {
            if (flats[i].flat_no == target_flat) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            std::cout << "Flat " << target_flat << " not found.\n";
            continue;
        }

        flats[index].show();

        int choice = 0;
        std::cout << "1. Pay due\n"
                  << "2. Add fine\n"
                  << "Choose action: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice.\n";
            continue;
        }

        double amount = 0.0;
        if (choice == 1) {
            std::cout << "Enter payment amount: ";
            if (!(std::cin >> amount)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid amount.\n";
                continue;
            }
            flats[index].pay_due(amount);
        } else if (choice == 2) {
            std::cout << "Enter fine amount: ";
            if (!(std::cin >> amount)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid amount.\n";
                continue;
            }
            flats[index].add_fine(amount);
        } else {
            std::cout << "Invalid action. Choose 1 or 2.\n";
            continue;
        }

        std::cout << "Updated: ";
        flats[index].show();
    }

    std::cout << "\n--- Final Society Register ---\n";
    print_register(flats, NUM_FLATS);

    return 0;
}
