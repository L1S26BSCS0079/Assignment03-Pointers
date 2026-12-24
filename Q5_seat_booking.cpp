/*
 * Name       : Muhammad Harmain
 * Reg No     : L1F24BSCS0079
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

// row[i]
void loadSeats(int* row, int n);

// moving pointer, no [ ]
void saveSeats(const int* row, int n);

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value);

// moving pointer, no [ ]
void markSeats(int* first, int count, int value);

// *(row + i), no [ ]
int  countFree(const int* row, int n);

int main() {
    const int NUM_SEATS = 20;
    int seats[NUM_SEATS];
    loadSeats(seats, NUM_SEATS);

    int choice = 0;
    do {
        cout << "===== Seat Booking =====" << endl;
        cout << "1. Show seats" << endl;
        cout << "2. Book seats" << endl;
        cout << "3. Cancel seats" << endl;
        cout << "4. Count free seats" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Seats: ";
            for (int i = 0; i < NUM_SEATS; i++) {
                cout << (seats[i] == 1 ? 'X' : '.');
            }
            cout << endl;
        }
        else if (choice == 2) {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || (start + count - 1) > NUM_SEATS) {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(seats + start - 1, count, 0)) {
                cout << "Seats not available!" << endl;
            }
            else {
                markSeats(seats + start - 1, count, 1);
                saveSeats(seats, NUM_SEATS);
                cout << "Booked seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        }
        else if (choice == 3) {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || (start + count - 1) > NUM_SEATS) {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(seats + start - 1, count, 1)) {
                cout << "Those seats are not all booked!" << endl;
            }
            else {
                markSeats(seats + start - 1, count, 0);
                saveSeats(seats, NUM_SEATS);
                cout << "Cancelled seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        }
        else if (choice == 4) {
            cout << "Free seats: " << countFree(seats, NUM_SEATS) << endl;
        }
        else if (choice == 5) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}

void loadSeats(int* row, int n) {
    for (int i = 0; i < n; i++) {
        row[i] = 0;
    }

    ifstream inFile("seats.txt");
    if (!inFile.is_open()) {
        return;
    }

    for (int i = 0; i < n; i++) {
        int val;
        if (!(inFile >> val)) {
            row[i] = 0;
        }
        else {
            row[i] = (val == 1) ? 1 : 0;
        }
    }
    inFile.close();
}

void saveSeats(const int* row, int n) {
    ofstream outFile("seats.txt");
    const int* end = row + n;
    for (const int* p = row; p < end; p++) {
        outFile << *p << " ";
    }
    outFile << endl;
    outFile.close();
}

bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (*(first + i) != value) {
            return false;
        }
    }
    return true;
}

void markSeats(int* first, int count, int value) {
    int* end = first + count;
    for (int* p = first; p < end; p++) {
        *p = value;
    }
}

int countFree(const int* row, int n) {
    int freeCount = 0;
    for (int i = 0; i < n; i++) {
        if (*(row + i) == 0) {
            freeCount++;
        }
    }
    return freeCount;
}
