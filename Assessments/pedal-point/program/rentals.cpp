// =============================================================
// Pedal Point - Bicycle Rental Management System (M4 / M5-A1)
// Client: Mr. Kunal Vyas, Sabarmati Riverfront, Ahmedabad
// Compile: g++ -Wall -std=c++17 rentals.cpp -o rentals
// =============================================================

#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

const int NUM_ITEMS = 6;
const int MAX_RENTALS = 500;
const string ITEMS_FILE = "items.txt";
const string RENTALS_FILE = "rentals.txt";

// -------------------------------------------------------------
// Abstract Base Class: Bike
// Holds shared private attributes and defines polymorphic API.
// -------------------------------------------------------------
class Bike {
private:
    int code;
    string name;
    double rate;
    double deposit;
    bool available;

public:
    Bike(int c, const string& n, double r, double d, bool avail = true)
        : code(0), name("Unknown"), rate(1.0), deposit(1.0), available(avail) {
        setCode(c);
        setName(n);
        setRate(r);
        setDeposit(d);
    }

    virtual ~Bike() {}

    // Getters
    int getCode() const { return code; }
    string getName() const { return name; }
    double getRate() const { return rate; }
    double getDeposit() const { return deposit; }
    bool isAvailable() const { return available; }

    // Setters with validation (reject values <= 0)
    bool setCode(int c) {
        if (c <= 0) {
            return false;
        }
        code = c;
        return true;
    }

    bool setName(const string& n) {
        if (n.empty()) {
            return false;
        }
        name = n;
        return true;
    }

    bool setRate(double r) {
        if (r <= 0.0) {
            return false;
        }
        rate = r;
        return true;
    }

    bool setDeposit(double d) {
        if (d <= 0.0) {
            return false;
        }
        deposit = d;
        return true;
    }

    void setAvailable(bool avail) {
        available = avail;
    }

    // Pure virtual functions overridden by derived bike classes
    virtual double charge(int days) const = 0;
    virtual int getType() const = 0;
    virtual string getTypeName() const = 0;
    virtual int getMaxDays() const = 0;
    virtual double getLateFeePerDay() const = 0;
    virtual string getRuleSummary() const = 0;

    // Virtual display function
    virtual void show() const {
        cout << left
             << setw(6) << code
             << setw(12) << name
             << setw(13) << getTypeName()
             << "Rs. " << right << setw(6) << fixed << setprecision(2) << rate
             << "   Rs. " << setw(7) << deposit
             << "   " << left << (available ? "Available" : "Rented")
             << endl;
    }

    double calculateLateFee(int bookedDays, int actualDays) const {
        if (actualDays <= bookedDays) {
            return 0.0;
        }
        return (actualDays - bookedDays) * getLateFeePerDay();
    }
};

// -------------------------------------------------------------
// Derived Class 1: CityBike (Type 1)
// Rs. 150/day, Deposit Rs. 500, Max 7 days, Late Rs. 300/day
// -------------------------------------------------------------
class CityBike : public Bike {
public:
    CityBike(int c, const string& n, double r = 150.0, double d = 500.0, bool avail = true)
        : Bike(c, n, r, d, avail) {}

    double charge(int days) const override {
        if (days <= 0) {
            return 0.0;
        }
        return days * getRate();
    }

    int getType() const override { return 1; }
    string getTypeName() const override { return "City Bike"; }
    int getMaxDays() const override { return 7; }
    double getLateFeePerDay() const override { return 300.0; }
    string getRuleSummary() const override {
        return "Max 7 days | Late fee Rs. 300/day";
    }
};

// -------------------------------------------------------------
// Derived Class 2: GearedBike (Type 2)
// Rs. 250/day, 10% off for 5+ days, Deposit Rs. 1000,
// Max 10 days, Late Rs. 400/day
// -------------------------------------------------------------
class GearedBike : public Bike {
public:
    GearedBike(int c, const string& n, double r = 250.0, double d = 1000.0, bool avail = true)
        : Bike(c, n, r, d, avail) {}

    double charge(int days) const override {
        if (days <= 0) {
            return 0.0;
        }
        double total = days * getRate();
        if (days >= 5) {
            total *= 0.90; // 10% discount for 5 or more days
        }
        return total;
    }

    int getType() const override { return 2; }
    string getTypeName() const override { return "Geared Bike"; }
    int getMaxDays() const override { return 10; }
    double getLateFeePerDay() const override { return 400.0; }
    string getRuleSummary() const override {
        return "10% off 5+ days | Max 10 days | Late fee Rs. 400/day";
    }
};

// -------------------------------------------------------------
// Derived Class 3: KidsBike (Type 3)
// Rs. 100/day, every 3rd day free, Deposit Rs. 300,
// Max 7 days, Late Rs. 150/day
// -------------------------------------------------------------
class KidsBike : public Bike {
public:
    KidsBike(int c, const string& n, double r = 100.0, double d = 300.0, bool avail = true)
        : Bike(c, n, r, d, avail) {}

    double charge(int days) const override {
        if (days <= 0) {
            return 0.0;
        }
        int freeDays = days / 3;
        int billedDays = days - freeDays;
        return billedDays * getRate();
    }

    int getType() const override { return 3; }
    string getTypeName() const override { return "Kids Bike"; }
    int getMaxDays() const override { return 7; }
    double getLateFeePerDay() const override { return 150.0; }
    string getRuleSummary() const override {
        return "Every 3rd day FREE | Max 7 days | Late fee Rs. 150/day";
    }
};

// -------------------------------------------------------------
// Rental Record Structure
// -------------------------------------------------------------
struct Rental {
    int id;
    int itemCode;
    string customerName;
    string phone;
    int days;
    double chargeAmount;
    double depositAmount;
    double lateFee;
    bool returned;
};

// -------------------------------------------------------------
// Helper Functions
// -------------------------------------------------------------
bool isValidPhone(const string& phone) {
    if (phone.length() != 10) {
        return false;
    }
    for (char ch : phone) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

bool readIntInput(const string& prompt, int& value) {
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

Bike* findBikeByCode(Bike* items[], int count, int code) {
    for (int i = 0; i < count; i++) {
        if (items[i]->getCode() == code) {
            return items[i];
        }
    }
    return nullptr;
}

int findOpenRentalByItem(const Rental rentals[], int rentalCount, int itemCode) {
    for (int i = 0; i < rentalCount; i++) {
        if (rentals[i].itemCode == itemCode && !rentals[i].returned) {
            return rentals[i].id;
        }
    }
    return -1;
}

int findRentalIndexById(const Rental rentals[], int rentalCount, int id) {
    for (int i = 0; i < rentalCount; i++) {
        if (rentals[i].id == id) {
            return i;
        }
    }
    return -1;
}

Bike* createBikeByType(int code, int type, const string& name,
                       double rate, double deposit, bool available) {
    if (type == 1) {
        return new CityBike(code, name, rate, deposit, available);
    } else if (type == 2) {
        return new GearedBike(code, name, rate, deposit, available);
    } else if (type == 3) {
        return new KidsBike(code, name, rate, deposit, available);
    }
    return nullptr;
}

void initDefaultItems(Bike* items[]) {
    items[0] = new CityBike(101, "Roadster", 150.0, 500.0, true);
    items[1] = new CityBike(102, "Breeze", 150.0, 500.0, true);
    items[2] = new GearedBike(103, "Ridge", 250.0, 1000.0, true);
    items[3] = new GearedBike(104, "Trail", 250.0, 1000.0, true);
    items[4] = new KidsBike(105, "Sparky", 100.0, 300.0, true);
    items[5] = new KidsBike(106, "Tiny", 100.0, 300.0, true);
}

void loadItems(Bike* items[]) {
    ifstream fin(ITEMS_FILE);
    if (!fin.is_open()) {
        initDefaultItems(items);
        cout << "First run detected: initialized 6 default bikes.\n";
        return;
    }

    int count = 0;
    int code = 0, type = 0, availInt = 1;
    string name;
    double rate = 0.0, deposit = 0.0;

    while (count < NUM_ITEMS && (fin >> code >> type >> name >> rate >> deposit >> availInt)) {
        Bike* b = createBikeByType(code, type, name, rate, deposit, availInt == 1);
        if (b != nullptr) {
            items[count++] = b;
        }
    }
    fin.close();

    if (count != NUM_ITEMS) {
        for (int i = 0; i < count; i++) {
            delete items[i];
            items[i] = nullptr;
        }
        initDefaultItems(items);
        cout << "items.txt was incomplete: restored 6 default bikes.\n";
    }
}

void saveItems(Bike* items[]) {
    ofstream fout(ITEMS_FILE);
    if (!fout.is_open()) {
        cout << "Error: could not save " << ITEMS_FILE << ".\n";
        return;
    }
    fout << fixed << setprecision(2);
    for (int i = 0; i < NUM_ITEMS; i++) {
        fout << items[i]->getCode() << " "
             << items[i]->getType() << " "
             << items[i]->getName() << " "
             << items[i]->getRate() << " "
             << items[i]->getDeposit() << " "
             << (items[i]->isAvailable() ? 1 : 0) << "\n";
    }
    fout.close();
}

void loadRentals(Rental rentals[], int& rentalCount, int& nextRentalId) {
    rentalCount = 0;
    nextRentalId = 1;

    ifstream fin(RENTALS_FILE);
    if (!fin.is_open()) {
        return;
    }

    int savedNextId = 1;
    if (!(fin >> savedNextId)) {
        fin.close();
        return;
    }
    if (savedNextId >= 1) {
        nextRentalId = savedNextId;
    }

    Rental r;
    int returnedInt = 0;
    while (rentalCount < MAX_RENTALS &&
           (fin >> r.id >> r.itemCode >> r.customerName >> r.phone
                >> r.days >> r.chargeAmount >> r.depositAmount >> r.lateFee >> returnedInt)) {
        r.returned = (returnedInt == 1);
        rentals[rentalCount++] = r;
        if (r.id >= nextRentalId) {
            nextRentalId = r.id + 1;
        }
    }
    fin.close();
}

void saveRentals(const Rental rentals[], int rentalCount, int nextRentalId) {
    ofstream fout(RENTALS_FILE);
    if (!fout.is_open()) {
        cout << "Error: could not save " << RENTALS_FILE << ".\n";
        return;
    }
    fout << nextRentalId << "\n";
    fout << fixed << setprecision(2);
    for (int i = 0; i < rentalCount; i++) {
        fout << rentals[i].id << " "
             << rentals[i].itemCode << " "
             << rentals[i].customerName << " "
             << rentals[i].phone << " "
             << rentals[i].days << " "
             << rentals[i].chargeAmount << " "
             << rentals[i].depositAmount << " "
             << rentals[i].lateFee << " "
             << (rentals[i].returned ? 1 : 0) << "\n";
    }
    fout.close();
}

// -------------------------------------------------------------
// Menu Actions
// -------------------------------------------------------------
void listItems(Bike* items[]) {
    cout << "\n-------------------- PEDAL POINT FLEET ---------------------\n";
    cout << left
         << setw(6) << "Code"
         << setw(12) << "Name"
         << setw(13) << "Type"
         << setw(13) << "Rate/Day"
         << setw(13) << "Deposit"
         << "Status\n";
    cout << "------------------------------------------------------------\n";
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i]->show();
    }
    cout << "------------------------------------------------------------\n";
}

void newRental(Bike* items[], Rental rentals[], int& rentalCount, int& nextRentalId) {
    if (rentalCount >= MAX_RENTALS) {
        cout << "Rental log is full. Cannot add more rentals.\n";
        return;
    }

    int code = 0;
    if (!readIntInput("Enter item code (101-106): ", code) || code < 101 || code > 106) {
        cout << "Rejected. Invalid item code. Enter a code between 101 and 106.\n";
        return;
    }

    Bike* bike = findBikeByCode(items, NUM_ITEMS, code);
    if (bike == nullptr) {
        cout << "Rejected. Item not found.\n";
        return;
    }

    if (!bike->isAvailable()) {
        int openId = findOpenRentalByItem(rentals, rentalCount, code);
        if (openId != -1) {
            cout << "Rejected. Item " << code << " is out on rental " << openId << ".\n";
        } else {
            cout << "Rejected. Item " << code << " is currently unavailable.\n";
        }
        return;
    }

    int days = 0;
    int maxDays = bike->getMaxDays();
    if (!readIntInput("Enter rental days: ", days)) {
        cout << "Rejected. Please enter a valid number of days.\n";
        return;
    }
    if (days <= 0) {
        cout << "Rejected. Rental days must be at least 1.\n";
        return;
    }
    if (days > maxDays) {
        string lowerType = bike->getTypeName();
        for (char& ch : lowerType) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        cout << "Rejected. A " << lowerType << " can be rented for at most "
             << maxDays << " days.\n";
        return;
    }

    string customerName;
    cout << "Enter customer name (single word): ";
    cin >> customerName;

    string phone;
    cout << "Enter 10-digit phone number: ";
    cin >> phone;
    if (!isValidPhone(phone)) {
        cout << "Rejected. Phone number must be exactly 10 digits.\n";
        return;
    }

    double rentalCharge = bike->charge(days);
    double deposit = bike->getDeposit();
    double payNow = rentalCharge + deposit;

    Rental r;
    r.id = nextRentalId++;
    r.itemCode = bike->getCode();
    r.customerName = customerName;
    r.phone = phone;
    r.days = days;
    r.chargeAmount = rentalCharge;
    r.depositAmount = deposit;
    r.lateFee = 0.0;
    r.returned = false;

    rentals[rentalCount++] = r;
    bike->setAvailable(false);

    cout << "\n==================== RENTAL RECEIPT ========================\n";
    cout << fixed << setprecision(2);
    cout << "Rental ID     : " << r.id << "\n";
    cout << "Customer      : " << r.customerName << "\n";
    cout << "Phone         : " << r.phone << "\n";
    cout << "Bike          : " << bike->getCode() << " " << bike->getName()
         << " (" << bike->getTypeName() << ")\n";
    cout << "Rental Days   : " << r.days << "\n";

    if (bike->getType() == 2 && days >= 5) {
        double raw = days * bike->getRate();
        cout << "Base Amount   : Rs. " << raw << " (10% discount applied)\n";
    } else if (bike->getType() == 3 && days >= 3) {
        int freeDays = days / 3;
        cout << "Offer Applied : " << freeDays << " free day(s) ("
             << (days - freeDays) << " billed)\n";
    }

    cout << "Rental Charge : Rs. " << r.chargeAmount << "\n";
    cout << "Deposit       : Rs. " << r.depositAmount << "\n";
    cout << "Pay Now       : Rs. " << payNow << "\n";
    cout << "============================================================\n";
}

void returnItem(Bike* items[], Rental rentals[], int rentalCount) {
    if (rentalCount == 0) {
        cout << "No rentals recorded yet.\n";
        return;
    }

    int id = 0;
    if (!readIntInput("Enter rental ID to return: ", id) || id <= 0) {
        cout << "Rejected. Invalid rental ID.\n";
        return;
    }

    int idx = findRentalIndexById(rentals, rentalCount, id);
    if (idx == -1) {
        cout << "Rejected. Rental ID " << id << " not found.\n";
        return;
    }

    Rental& r = rentals[idx];
    if (r.returned) {
        cout << "Rejected. Rental ID " << id << " has already been returned.\n";
        return;
    }

    int actualDays = 0;
    if (!readIntInput("Enter days actually used: ", actualDays) || actualDays <= 0) {
        cout << "Rejected. Days actually used must be at least 1.\n";
        return;
    }

    Bike* bike = findBikeByCode(items, NUM_ITEMS, r.itemCode);
    if (bike == nullptr) {
        cout << "Error: associated bike not found.\n";
        return;
    }

    double lateFee = bike->calculateLateFee(r.days, actualDays);
    double refund = r.depositAmount - lateFee;
    int extraDays = (actualDays > r.days) ? (actualDays - r.days) : 0;

    r.lateFee = lateFee;
    r.returned = true;
    bike->setAvailable(true);

    cout << "\n==================== RETURN SUMMARY ========================\n";
    cout << fixed << setprecision(2);
    cout << "Rental ID      : " << r.id << "\n";
    cout << "Customer       : " << r.customerName << "\n";
    cout << "Bike           : " << bike->getCode() << " " << bike->getName() << "\n";
    cout << "Booked Days    : " << r.days << " | Used Days: " << actualDays
         << " | Extra Days: " << extraDays << "\n";
    cout << "Late Fee       : Rs. " << lateFee << "\n";
    cout << "Deposit Refund : Rs. " << refund << "\n";
    if (refund < 0.0) {
        cout << "Extra Due      : Rs. " << (-refund) << " (beyond deposit)\n";
    }
    cout << "Status         : Item " << bike->getCode() << " is now available.\n";
    cout << "============================================================\n";
}

void searchByType(Bike* items[]) {
    int type = 0;
    if (!readIntInput("Enter bike type (1 City, 2 Geared, 3 Kids): ", type) ||
        type < 1 || type > 3) {
        cout << "Rejected. Type must be 1, 2, or 3.\n";
        return;
    }

    cout << "\n---------------- SEARCH RESULTS (TYPE " << type << ") -------------------\n";
    bool found = false;
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i]->getType() == type) {
            if (!found) {
                cout << "Category: " << items[i]->getTypeName()
                     << " (" << items[i]->getRuleSummary() << ")\n";
                cout << left
                     << setw(6) << "Code"
                     << setw(12) << "Name"
                     << setw(13) << "Type"
                     << setw(13) << "Rate/Day"
                     << setw(13) << "Deposit"
                     << "Status\n";
                cout << "------------------------------------------------------------\n";
                found = true;
            }
            items[i]->show();
        }
    }
    cout << "------------------------------------------------------------\n";
}

void rentalReport(Bike* items[], const Rental rentals[], int rentalCount, int nextRentalId) {
    cout << "\n==================== RENTAL REPORT =========================\n";
    if (rentalCount == 0) {
        cout << "No rentals recorded.\n";
    } else {
        cout << left
             << setw(5) << "ID"
             << setw(12) << "Customer"
             << setw(6) << "Item"
             << setw(6) << "Days"
             << setw(13) << "Charge"
             << setw(12) << "Late Fee"
             << "Status\n";
        cout << "------------------------------------------------------------\n";
    }

    double totalCharges = 0.0;
    double totalLateFees = 0.0;

    cout << fixed << setprecision(2);
    for (int i = 0; i < rentalCount; i++) {
        cout << left
             << setw(5) << rentals[i].id
             << setw(12) << rentals[i].customerName
             << setw(6) << rentals[i].itemCode
             << setw(6) << rentals[i].days
             << "Rs. " << right << setw(7) << rentals[i].chargeAmount << "  "
             << "Rs. " << setw(6) << rentals[i].lateFee << "  "
             << left << (rentals[i].returned ? "returned" : "open")
             << "\n";
        totalCharges += rentals[i].chargeAmount;
        totalLateFees += rentals[i].lateFee;
    }

    int outCount = 0;
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (!items[i]->isAvailable()) {
            outCount++;
        }
    }

    cout << "------------------------------------------------------------\n";
    cout << "Items out       : " << outCount << " of " << NUM_ITEMS << "\n";
    cout << "Total charges   : Rs. " << totalCharges << "\n";
    cout << "Total late fees : Rs. " << totalLateFees << "\n";
    cout << "Next rental ID  : " << nextRentalId << "\n";
    cout << "============================================================\n";
}

void cleanup(Bike* items[]) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        delete items[i];
        items[i] = nullptr;
    }
}

// -------------------------------------------------------------
// Main Menu Loop (uses only public functions)
// -------------------------------------------------------------
int main() {
    Bike* items[NUM_ITEMS] = {nullptr};
    Rental rentals[MAX_RENTALS];
    int rentalCount = 0;
    int nextRentalId = 1;

    loadItems(items);
    loadRentals(rentals, rentalCount, nextRentalId);

    cout << "\n============================================================\n";
    cout << "       PEDAL POINT - BICYCLE RENTAL MANAGEMENT SYSTEM       \n";
    cout << "           Sabarmati Riverfront, Ahmedabad                  \n";
    cout << "============================================================\n";

    int choice = 0;
    do {
        cout << "\n--- MAIN MENU ---\n";
        cout << "1. List Items\n";
        cout << "2. New Rental\n";
        cout << "3. Return Item\n";
        cout << "4. Search By Type\n";
        cout << "5. Rental Report\n";
        cout << "6. Save & Exit\n";

        if (!readIntInput("Enter choice (1-6): ", choice) || choice < 1 || choice > 6) {
            cout << "Invalid choice. Please enter a number from 1 to 6.\n";
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                listItems(items);
                break;
            case 2:
                newRental(items, rentals, rentalCount, nextRentalId);
                break;
            case 3:
                returnItem(items, rentals, rentalCount);
                break;
            case 4:
                searchByType(items);
                break;
            case 5:
                rentalReport(items, rentals, rentalCount, nextRentalId);
                break;
            case 6:
                saveItems(items);
                saveRentals(rentals, rentalCount, nextRentalId);
                cout << "Data saved to " << ITEMS_FILE << " and " << RENTALS_FILE
                     << ". Goodbye!\n";
                break;
        }
    } while (choice != 6);

    cleanup(items);
    return 0;
}
