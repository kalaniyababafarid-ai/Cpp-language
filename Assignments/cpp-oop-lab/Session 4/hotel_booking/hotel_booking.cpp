#include <iostream>
#include <string>

// Base class
class Room {
public:
    int room_no;
    std::string guest;
    int nights;

    void show() const {
        std::cout << "Room No: " << room_no
                  << ", Guest: " << guest
                  << ", Nights: " << nights << '\n';
    }
};

// Task 1: Single inheritance (StandardRoom -> Room)
class StandardRoom : public Room {
public:
    bool breakfast;
};

// Task 2: Hierarchical inheritance (DeluxeRoom -> Room)
class DeluxeRoom : public Room {
public:
    double ac_charge;

    void show_ac_charge() const {
        std::cout << "AC Charge: Rs. " << ac_charge << '\n';
    }
};

// Task 3: Multilevel inheritance (SuiteRoom -> DeluxeRoom -> Room)
class SuiteRoom : public DeluxeRoom {
public:
    bool has_lounge;
};

// Task 4: One function to bill any Room or derived room type
double basic_bill(const Room& r, double rate) {
    return r.nights * rate;
}

int main() {
    // Task 1: StandardRoom object (2 nights)
    StandardRoom standard;
    standard.room_no = 101;
    standard.guest = "Aarav";
    standard.nights = 2;
    standard.breakfast = true;

    std::cout << "=== Standard Room (Single Inheritance) ===\n";
    standard.show();
    std::cout << "Room No: " << standard.room_no
              << ", Guest: " << standard.guest
              << ", Nights: " << standard.nights
              << ", Breakfast: " << (standard.breakfast ? "Yes" : "No") << "\n\n";

    // Task 2: DeluxeRoom object (3 nights)
    DeluxeRoom deluxe;
    deluxe.room_no = 202;
    deluxe.guest = "Diya";
    deluxe.nights = 3;
    deluxe.ac_charge = 500.0;

    std::cout << "=== Deluxe Room (Hierarchical Inheritance) ===\n";
    deluxe.show();
    deluxe.show_ac_charge();
    std::cout << "Room No: " << deluxe.room_no
              << ", Guest: " << deluxe.guest
              << ", Nights: " << deluxe.nights
              << ", AC Charge: Rs. " << deluxe.ac_charge << "\n\n";

    // Task 3: SuiteRoom object (1 night)
    SuiteRoom suite;
    suite.room_no = 301;
    suite.guest = "Rohan";
    suite.nights = 1;
    suite.ac_charge = 800.0;
    suite.has_lounge = true;

    std::cout << "=== Suite Room (Multilevel Inheritance) ===\n";
    // Call one function inherited from Room and one from DeluxeRoom
    suite.show();
    suite.show_ac_charge();
    // Print all fields
    std::cout << "Room No: " << suite.room_no
              << ", Guest: " << suite.guest
              << ", Nights: " << suite.nights
              << ", AC Charge: Rs. " << suite.ac_charge
              << ", Has Lounge: " << (suite.has_lounge ? "Yes" : "No") << "\n\n";

    // Task 4: Basic bills via const Room&
    std::cout << "=== Basic Bills ===\n";
    std::cout << "StandardRoom (2 nights @ Rs. 1500): Rs. "
              << basic_bill(standard, 1500.0) << '\n';
    std::cout << "DeluxeRoom (3 nights @ Rs. 2500): Rs. "
              << basic_bill(deluxe, 2500.0) << '\n';
    std::cout << "SuiteRoom (1 night @ Rs. 4000): Rs. "
              << basic_bill(suite, 4000.0) << '\n';

    return 0;
}
