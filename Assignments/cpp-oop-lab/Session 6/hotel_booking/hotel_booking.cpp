#include <iomanip>
#include <iostream>
#include <string>

// Session 6: Encapsulation & Abstraction
// Abstract base class Room with private core data members and pure virtual tariff().
class Room {
private:
    int room_no;
    std::string guest;
    int nights;

public:
    Room() : room_no(0), guest("Unknown"), nights(1) {}

    Room(int r, const std::string& g, int n)
        : room_no(r), guest(g), nights(1) {
        set_nights(n);
    }

    virtual ~Room() = default;

    int get_room_no() const { return room_no; }
    const std::string& get_guest() const { return guest; }
    int get_nights() const { return nights; }

    void set_room_no(int r) { room_no = r; }
    void set_guest(const std::string& g) { guest = g; }

    void set_nights(int n) {
        if (n < 1) {
            std::cout << "Invalid nights (" << n
                      << ") for Room " << room_no
                      << ". Keeping old value: " << nights << '\n';
            return;
        }
        nights = n;
    }

    // Pure virtual function: Room is abstract and provides no body for tariff().
    virtual double tariff() const = 0;

    virtual void show() const {
        std::cout << "Room " << std::setw(3) << get_room_no()
                  << " | Guest: " << std::left << std::setw(10) << get_guest()
                  << std::right << " | Nights: " << get_nights()
                  << " | Tariff: Rs. " << std::fixed << std::setprecision(2)
                  << tariff() << '\n';
    }
};

class StandardRoom : public Room {
protected:
    bool breakfast;

public:
    StandardRoom(int r, const std::string& g, int n, bool include_breakfast)
        : Room(r, g, n), breakfast(include_breakfast) {}

    bool get_breakfast() const { return breakfast; }
    void set_breakfast(bool include_breakfast) { breakfast = include_breakfast; }

    double tariff() const override {
        double per_night = 1500.0 + (breakfast ? 300.0 : 0.0);
        return per_night * get_nights();
    }

    void show() const override {
        std::cout << "Standard | Room " << std::setw(3) << get_room_no()
                  << " | Guest: " << std::left << std::setw(10) << get_guest()
                  << std::right << " | Nights: " << get_nights()
                  << " | Breakfast: " << (breakfast ? "Yes" : "No ")
                  << " | Tariff: Rs. " << std::fixed << std::setprecision(2)
                  << tariff() << '\n';
    }
};

class DeluxeRoom : public Room {
protected:
    double ac_charge;

public:
    DeluxeRoom(int r, const std::string& g, int n, double ac)
        : Room(r, g, n), ac_charge(0.0) {
        set_ac_charge(ac);
    }

    double get_ac_charge() const { return ac_charge; }

    void set_ac_charge(double ac) {
        if (ac < 0.0) {
            std::cout << "Invalid AC charge (" << ac
                      << ") for Room " << get_room_no()
                      << ". Keeping old value: " << ac_charge << '\n';
            return;
        }
        ac_charge = ac;
    }

    double tariff() const override {
        double per_night = 3000.0 + ac_charge;
        return per_night * get_nights();
    }

    void show() const override {
        std::cout << "Deluxe   | Room " << std::setw(3) << get_room_no()
                  << " | Guest: " << std::left << std::setw(10) << get_guest()
                  << std::right << " | Nights: " << get_nights()
                  << " | AC: Rs. " << std::setw(6) << std::fixed << std::setprecision(2) << ac_charge
                  << " | Tariff: Rs. " << std::fixed << std::setprecision(2)
                  << tariff() << '\n';
    }
};

class SuiteRoom : public DeluxeRoom {
protected:
    bool has_lounge;

public:
    SuiteRoom(int r, const std::string& g, int n, double ac, bool lounge)
        : DeluxeRoom(r, g, n, ac), has_lounge(lounge) {}

    bool get_has_lounge() const { return has_lounge; }
    void set_has_lounge(bool lounge) { has_lounge = lounge; }

    double tariff() const override {
        // Reads protected member ac_charge directly from DeluxeRoom
        double per_night = 5000.0 + ac_charge + (has_lounge ? 1500.0 : 0.0);
        return per_night * get_nights();
    }

    void show() const override {
        std::cout << "Suite    | Room " << std::setw(3) << get_room_no()
                  << " | Guest: " << std::left << std::setw(10) << get_guest()
                  << std::right << " | Nights: " << get_nights()
                  << " | AC: Rs. " << std::setw(6) << std::fixed << std::setprecision(2) << ac_charge
                  << " | Lounge: " << (has_lounge ? "Yes" : "No ")
                  << " | Tariff: Rs. " << std::fixed << std::setprecision(2)
                  << tariff() << '\n';
    }
};

static void print_bookings(Room* const rooms[], int count) {
    double total = 0.0;
    std::cout << "---------------------------------------------------------------------------------------\n";
    for (int i = 0; i < count; ++i) {
        rooms[i]->show();
        total += rooms[i]->tariff();
    }
    std::cout << "---------------------------------------------------------------------------------------\n";
    std::cout << "Total Booking Tariff: Rs. " << std::fixed << std::setprecision(2) << total << "\n\n";
}

int main() {
    StandardRoom s1(101, "Aarav", 2, true);
    StandardRoom s2(102, "Priya", 3, false);
    DeluxeRoom d1(201, "Rohan", 2, 500.0);
    DeluxeRoom d2(202, "Meera", 4, 700.0);
    SuiteRoom su1(301, "Kabir", 2, 800.0, true);
    SuiteRoom su2(302, "Ananya", 1, 600.0, false);

    const int NUM_ROOMS = 6;
    Room* rooms[NUM_ROOMS] = {&s1, &s2, &d1, &d2, &su1, &su2};

    std::cout << "=== Initial Bookings (via abstract Room* array) ===\n";
    print_bookings(rooms, NUM_ROOMS);

    std::cout << "=== Task 1: Testing set_nights() Validation ===\n";
    std::cout << "Before invalid updates, Room " << s1.get_room_no()
              << " nights = " << s1.get_nights() << '\n';
    s1.set_nights(0);
    s1.set_nights(-3);
    std::cout << "After invalid updates (0 and -3), Room " << s1.get_room_no()
              << " nights = " << s1.get_nights() << '\n';
    s1.set_nights(4);
    std::cout << "After valid update (4), Room " << s1.get_room_no()
              << " nights = " << s1.get_nights() << "\n\n";

    std::cout << "=== Task 2: Updating Protected Members via Public Setters ===\n";
    s2.set_breakfast(true);
    d1.set_ac_charge(650.0);
    su2.set_has_lounge(true);
    su2.set_ac_charge(900.0);
    std::cout << "Updated Room " << s2.get_room_no() << " breakfast = "
              << (s2.get_breakfast() ? "Yes" : "No") << '\n';
    std::cout << "Updated Room " << d1.get_room_no() << " AC charge = Rs. "
              << std::fixed << std::setprecision(2) << d1.get_ac_charge() << '\n';
    std::cout << "Updated Room " << su2.get_room_no() << " lounge = "
              << (su2.get_has_lounge() ? "Yes" : "No")
              << ", AC charge = Rs. " << su2.get_ac_charge() << "\n\n";

    std::cout << "=== Final Bookings (via abstract Room* array) ===\n";
    print_bookings(rooms, NUM_ROOMS);

    return 0;
}
