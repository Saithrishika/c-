#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Room {
public:
    int roomNumber;
    string roomType;
    bool isBooked;

    Room(int number, string type) {
        roomNumber = number;
        roomType = type;
        isBooked = false;
    }
};

class Reservation {
public:
    string customerName;
    string contactNumber;
    int roomNumber;
    string checkInDate;
    string checkOutDate;

    void display() {
        cout << "\n--- Reservation Details ---\n";
        cout << "Customer Name  : " << customerName << endl;
        cout << "Contact Number : " << contactNumber << endl;
        cout << "Room Number    : " << roomNumber << endl;
        cout << "Check-In Date  : " << checkInDate << endl;
        cout << "Check-Out Date : " << checkOutDate << endl;
        cout << "-----------------------------\n";
    }
};

vector<Room> rooms;
vector<Reservation> reservations;

void initializeRooms() {
    for (int i = 1; i <= 5; ++i)
        rooms.push_back(Room(i, "Single"));

    for (int i = 6; i <= 10; ++i)
        rooms.push_back(Room(i, "Double"));

    for (int i = 11; i <= 15; ++i)
        rooms.push_back(Room(i, "Deluxe"));
}

void viewAvailableRooms() {
    cout << "\nAvailable Rooms:\n";
    for (auto &room : rooms) {
        if (!room.isBooked)
            cout << "Room " << room.roomNumber << " - " << room.roomType << endl;
    }
}

void bookRoom() {
    string name, contact, type, checkIn, checkOut;
    cout << "\nEnter your name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter contact number: ";
    getline(cin, contact);

    cout << "Enter preferred room type (Single/Double/Deluxe): ";
    getline(cin, type);

    Room* selectedRoom = nullptr;
    for (auto &room : rooms) {
        if (!room.isBooked && room.roomType == type) {
            selectedRoom = &room;
            break;
        }
    }

    if (selectedRoom == nullptr) {
        cout << "Sorry, no available rooms of the selected type.\n";
        return;
    }

    cout << "Enter check-in date (YYYY-MM-DD): ";
    getline(cin, checkIn);
    cout << "Enter check-out date (YYYY-MM-DD): ";
    getline(cin, checkOut);

    Reservation res;
    res.customerName = name;
    res.contactNumber = contact;
    res.roomNumber = selectedRoom->roomNumber;
    res.checkInDate = checkIn;
    res.checkOutDate = checkOut;

    reservations.push_back(res);
    selectedRoom->isBooked = true;

    cout << "Room " << selectedRoom->roomNumber << " booked successfully!\n";
}

void viewReservations() {
    if (reservations.empty()) {
        cout << "No reservations yet.\n";
        return;
    }

    for (auto &res : reservations) {
        res.display();
    }
}

int main() {
    initializeRooms();
    int choice;

    do {
        cout << "\n===== Hotel Reservation System =====\n";
        cout << "1. View Available Rooms\n";
        cout << "2. Book a Room\n";
        cout << "3. View Reservations\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                viewAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                viewReservations();
                break;
            case 4:
                cout << "Thank you for using the system!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
