#include <iostream>
#include <cstddef>

using namespace std;


class ConsoleUI {
public:
    static void showWelcomeBanner() {
        cout << "==============================================\n";
        cout << "   SMART RIDE-HAILING & DYNAMIC FARE ENGINE   \n";
        cout << "==============================================\n";
    }

    static void showVehicleMenu() {
        cout << "\n--- Choose a Vehicle ---\n";
        cout << "1. Bike     (Base: PKR 60  | Per KM: PKR 20)\n";
        cout << "2. Rickshaw (Base: PKR 120 | Per KM: PKR 35)\n";
        cout << "3. Car      (Base: PKR 250 | Per KM: PKR 60 + Optional AC)\n";
    }

    static void printFareReceipt(Vehicle* vehiclePtr, double distanceKm, bool isPeakHour, bool acOn, double totalFare) {
        if (vehiclePtr == NULL) {
            return;
        }
        cout << "\n==============================================\n";
        cout << "              SMART RIDE RECEIPT              \n";
        cout << "==============================================\n";
        vehiclePtr->showFareDetails(distanceKm, isPeakHour, acOn, totalFare);
        cout << "==============================================\n";
    }

    static void showExitMessage() {
        cout << "\nThank you for using Smart Ride-Hailing Engine!\n";
    }
};
