#include <iostream>
#include <string>

class Room {
protected:
    int room_no;
    std::string guest;
    int nights;

public:
    Room(int room_no, const std::string& guest, int nights)
        : room_no(room_no), guest(guest), nights(nights) {}

    virtual ~Room() = default;

    void show() const {
        std::cout << "Room " << room_no
                  << " | Guest: " << guest
                  << " | Nights: " << nights << '\n';
    }

    int getRoomNo() const { return room_no; }
    const std::string& getGuest() const { return guest; }

    // Task 1: Compile-time polymorphism (function overloading)
    double bill(double rate) {
        return nights * rate;
    }

    double bill(double rate, double discount_percent) {
        double base = bill(rate);
        return base - (base * discount_percent / 100.0);
    }

    double bill(double rate, double discount_percent, double gst_percent) {
        double after_discount = bill(rate, discount_percent);
        return after_discount + (after_discount * gst_percent / 100.0);
    }

    // Task 2: Runtime polymorphism (virtual function to override)
    virtual double tariff() {
        return 1000.0;
    }
};

class StandardRoom : public Room {
private:
    bool breakfast;

public:
    StandardRoom(int room_no, const std::string& guest, int nights, bool breakfast)
        : Room(room_no, guest, nights), breakfast(breakfast) {}

    double tariff() override {
        return breakfast ? 1500.0 + 200.0 : 1500.0;
    }
};

class DeluxeRoom : public Room {
private:
    double ac_charge;

public:
    DeluxeRoom(int room_no, const std::string& guest, int nights, double ac_charge)
        : Room(room_no, guest, nights), ac_charge(ac_charge) {}

    double tariff() override {
        return 2500.0 + ac_charge;
    }
};

class SuiteRoom : public Room {
private:
    bool has_lounge;

public:
    SuiteRoom(int room_no, const std::string& guest, int nights, bool has_lounge)
        : Room(room_no, guest, nights), has_lounge(has_lounge) {}

    double tariff() override {
        return has_lounge ? 4000.0 + 500.0 : 4000.0;
    }
};

int main() {
    // Task 1: Overloaded bill() calls for 2 nights at Rs. 2000, 10% discount, 12% GST
    Room baseRoom(100, "Aarav", 2);
    std::cout << "=== Task 1: Function Overloading (bill) ===\n";
    baseRoom.show();
    std::cout << "bill(2000)         = " << baseRoom.bill(2000) << '\n';
    std::cout << "bill(2000, 10)     = " << baseRoom.bill(2000, 10) << '\n';
    std::cout << "bill(2000, 10, 12) = " << baseRoom.bill(2000, 10, 12) << "\n\n";

    // Task 3: Six rooms (two of each child type) on the stack (no new)
    StandardRoom s1(101, "Priya", 3, true);
    StandardRoom s2(102, "Vikram", 2, false);
    DeluxeRoom d1(201, "Rohan", 2, 400.0);
    DeluxeRoom d2(202, "Meera", 3, 600.0);
    SuiteRoom u1(301, "Ananya", 4, true);
    SuiteRoom u2(302, "Kabir", 1, false);

    // Task 2: Direct tariff() call for one object of each of the four classes
    std::cout << "=== Task 2: Direct tariff() Calls ===\n";
    std::cout << "Room         (100): " << baseRoom.tariff() << '\n';
    std::cout << "StandardRoom (101, breakfast=true):  " << s1.tariff() << '\n';
    std::cout << "DeluxeRoom   (201, ac_charge=400):   " << d1.tariff() << '\n';
    std::cout << "SuiteRoom    (301, has_lounge=true): " << u1.tariff() << "\n\n";

    // Task 3 & 4: Base-class pointer array using address-of (&)
    Room* rooms[6] = { &s1, &s2, &d1, &d2, &u1, &u2 };

    std::cout << "=== Task 3: Polymorphic Loop via Room* rooms[6] ===\n";
    double total_daily_income = 0.0;
    for (int i = 0; i < 6; ++i) {
        double t = rooms[i]->tariff();
        std::cout << "rooms[" << i << "] -> Room " << rooms[i]->getRoomNo()
                  << " (" << rooms[i]->getGuest() << ") tariff: "
                  << t << '\n';
        total_daily_income += t;
    }
    std::cout << "Total daily income: " << total_daily_income << '\n';

    return 0;
}
