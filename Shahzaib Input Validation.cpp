#include <iostream>
#include <string>
#include <limits>
#include <cstddef>

using namespace std;
void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidVehicleChoice() {
    int choice;
    while (true) {
        cout << "Enter vehicle choice (1-3): ";
        if (cin >> choice && choice >= 1 && choice <= 3) {
            return choice;
        }
        cout << "Invalid input! Please enter 1, 2, or 3.\n";
        clearInputStream();
    }
}

double getValidDistance() {
    double distanceKm;
    while (true) {
        cout << "Enter ride distance in km (0.5 to 500): ";
        if (cin >> distanceKm && distanceKm >= 0.5 && distanceKm <= 500.0) {
            return distanceKm;
        }
        cout << "Invalid distance! Enter a value between 0.5 and 500.0 km.\n";
        clearInputStream();
    }
}

double getValidDriverRating() {
    double rating;
    while (true) {
        cout << "Enter driver rating (0.0 to 5.0): ";
        if (cin >> rating && rating >= 0.0 && rating <= 5.0) {
            return rating;
        }
        cout << "Invalid rating! Enter a value between 0.0 and 5.0.\n";
        clearInputStream();
    }
}

bool getYesNoInput(string prompt) {
    char answer;
    while (true) {
        cout << prompt << " (y/n): ";
        if (cin >> answer) {
            if (answer == 'y' || answer == 'Y') {
                return true;
            }
            if (answer == 'n' || answer == 'N') {
                return false;
            }
        }
        cout << "Invalid input! Please type 'y' for Yes or 'n' for No.\n";
        clearInputStream();
    }
}
