#include <iostream>
#include <vector>
#include "sqlite3.h"

#include <iomanip>
using namespace std;

// ----------------- ROOM CLASS ------------------
class Room {
public:
    int roomNumber;
    string type;
    double price;
    bool isAvailable;

    Room(int rn, string t, double p, bool a) {
        roomNumber = rn;
        type = t;
        price = p;
        isAvailable = a;
    }
};

// ----------------- BOOKING CLASS ------------------
class Booking {
public:
    string name;
    int roomNumber;
    int days;
    double totalPrice;

    void display() {
        cout << "\n--- BOOKING DETAILS ---\n";
        cout << "Name: " << name << endl;
        cout << "Room Number: " << roomNumber << endl;
        cout << "Days: " << days << endl;
        cout << "Total Price: " << totalPrice << endl;
    }
};

// GLOBAL BOOKING LIST
vector<Booking> bookings;

// ----------------- DISPLAY TABLE ------------------
void displayTable(const vector<Room>& rooms) {

    cout << "\n----------- ROOM LIST (TABLE VIEW) -----------\n";

    cout << left << setw(10) << "Room No"
         << setw(12) << "Type"
         << setw(10) << "Price"
         << setw(12) << "Available"
         << endl;

    cout << "-----------------------------------------------\n";

    for (const auto& r : rooms) {
        cout << left << setw(10) << r.roomNumber
             << setw(12) << r.type
             << setw(10) << r.price
             << setw(12) << (r.isAvailable ? "Yes" : "No")
             << endl;
    }
}

// ----------------- BOOK ROOM ------------------
void bookRoom(vector<Booking>& bookings, vector<Room>& rooms) {
    Booking b;
    cout << "Enter your name: ";
    cin >> b.name;

    cout << "Enter room number to book: ";
    cin >> b.roomNumber;

    cout << "Enter number of days: ";
    cin >> b.days;

    bool found = false;

    for (auto& r : rooms) {
        if (r.roomNumber == b.roomNumber) {
            found = true;

            if (!r.isAvailable) {
                cout << "❌ Room already booked!\n";
                return;
            }

            r.isAvailable = false; // mark unavailable
            b.totalPrice = b.days * r.price;

            bookings.push_back(b);

            cout << "\nBooking successful!\n";
            b.display();
            return;
        }
    }

    if (!found)
        cout << "Invalid room number!\n";
}

// ----------------- CANCEL BOOKING ------------------
void cancelBooking(vector<Booking>& bookings, vector<Room>& rooms) {
    int roomNo;
    cout << "Enter room number to cancel: ";
    cin >> roomNo;

    for (int i = 0; i < bookings.size(); i++) {
        if (bookings[i].roomNumber == roomNo) {

            // Make room available again
            for (auto& r : rooms) {
                if (r.roomNumber == roomNo) {
                    r.isAvailable = true;
                    break;
                }
            }

            bookings.erase(bookings.begin() + i);

            cout << "Booking cancelled successfully!\n";
            return;
        }
    }

    cout << "No booking found for this room!\n";
}

// ----------------- MAIN PROGRAM ------------------
int main() {
    vector<Room> rooms = {
        Room(101, "Single", 1200, true),
        Room(102, "Double", 2000, true),
        Room(103, "Suite", 3500, false),
        Room(104, "Single", 1200, true),
        Room(105, "Double", 2000, false),
        Room(106, "Suite", 3500, true),

        Room(201, "Single", 1300, true),
        Room(202, "Double", 2100, true),
        Room(203, "Suite", 3600, true),
        Room(204, "Single", 1300, true),
        Room(205, "Double", 2100, false),
        Room(206, "Suite", 3600, true)
    };

    int choice;

    while (true) {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
        cout << "1. Show All Rooms\n";
        cout << "2. Book a Room\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: displayTable(rooms); break;
            case 2: bookRoom(bookings, rooms); break;
            case 3: cancelBooking(bookings, rooms); break;
            case 4:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}
