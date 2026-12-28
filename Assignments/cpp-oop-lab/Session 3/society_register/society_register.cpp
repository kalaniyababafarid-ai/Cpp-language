#include <iomanip>
#include <iostream>
#include <string>
#include <utility>

// Session 3: Constructors & Destructors
class Flat {
public:
    int flat_no;
    std::string owner;
    double due;

    Flat();
    Flat(int no, std::string name, double amount);
    Flat(const Flat& other);
    ~Flat();

    void show() const;
    void pay_due(double amount);
    void add_fine(double amount);
};

Flat::Flat() : flat_no(0), owner("Vacant"), due(0.0) {
    std::cout << "Default constructor called: Flat " << flat_no << '\n';
}

Flat::Flat(int no, std::string name, double amount)
    : flat_no(no), owner(std::move(name)), due(amount) {
    std::cout << "Parameterized constructor called: Flat " << flat_no << '\n';
}

Flat::Flat(const Flat& other)
    : flat_no(other.flat_no), owner(other.owner + " (copy)"), due(other.due) {
    std::cout << "Copy constructor called\n";
}

Flat::~Flat() {
    std::cout << "Flat closed: " << flat_no << '\n';
}

void Flat::show() const {
    std::cout << "Flat " << std::setw(3) << flat_no
              << " | Owner: " << std::left << std::setw(14) << owner
              << std::right << " | Due: Rs. "
              << std::fixed << std::setprecision(2) << due << '\n';
}

void Flat::pay_due(double amount) {
    if (amount <= 0.0) {
        std::cout << "Payment amount must be greater than 0.\n";
        return;
    }
    if (amount >= due) {
        due = 0.0;
    } else {
        due -= amount;
    }
}

void Flat::add_fine(double amount) {
    if (amount <= 0.0) {
        std::cout << "Fine amount must be greater than 0.\n";
        return;
    }
    due += amount;
}

void print_receipt(Flat f) {
    std::cout << "----- Maintenance Receipt -----\n";
    f.show();
    std::cout << "-------------------------------\n";
}

int main() {
    // ------------------------------------------------------------------
    // Task 1: Default and parameterized constructors
    // ------------------------------------------------------------------
    std::cout << "=== Task 1: Default & Parameterized Constructors ===\n";
    Flat vacant_flat;
    Flat flat_a(101, "Aarav", 1200.0);
    vacant_flat.show();
    flat_a.show();
    std::cout << '\n';

    // ------------------------------------------------------------------
    // Task 2: Copy constructor
    // ------------------------------------------------------------------
    std::cout << "=== Task 2: Copy Constructor ===\n";
    Flat flat_b = flat_a;
    flat_b.add_fine(500.0);
    std::cout << "Original flat_a: ";
    flat_a.show();
    std::cout << "Modified flat_b: ";
    flat_b.show();
    std::cout << '\n';

    // ------------------------------------------------------------------
    // Task 3: Destructor order inside nested blocks (no new)
    // ------------------------------------------------------------------
    std::cout << "=== Task 3: Nested Blocks & Destructor Order ===\n";
    std::cout << "--- Before outer block ---\n";
    {
        Flat outer_flat(201, "Priya", 1500.0);
        outer_flat.show();

        std::cout << "--- Before inner block ---\n";
        {
            Flat inner_flat1(202, "Rohan", 2000.0);
            Flat inner_flat2(301, "Meera", 2500.0);
            inner_flat1.show();
            inner_flat2.show();
        }
        std::cout << "--- After inner block ---\n";
    }
    std::cout << "--- After outer block ---\n\n";

    // ------------------------------------------------------------------
    // Task 4: Pass-by-value receipt function
    // ------------------------------------------------------------------
    std::cout << "=== Task 4: print_receipt(Flat f) ===\n";
    print_receipt(flat_a);
    std::cout << "After print_receipt call\n\n";

    std::cout << "=== End of main (remaining flats close in reverse order) ===\n";
    return 0;
}
