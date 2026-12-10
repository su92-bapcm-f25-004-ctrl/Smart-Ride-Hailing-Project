#include <iostream>
#include <iomanip>
#include <cstddef>

using namespace std;
class RideEngine {
private:
    int totalRidesProcessed;
    double totalFareCollected;

public:
    RideEngine() {
        totalRidesProcessed = 0;
        totalFareCollected = 0.0;
    }

    // Dynamically allocate a vehicle object on the heap using new
    Vehicle* createVehicle(int choice, double rating) {
        Vehicle* vehiclePtr = NULL;
        if (choice == 1) {
            vehiclePtr = new Bike(rating);
        } else if (choice == 2) {
            vehiclePtr = new Rickshaw(rating);
        } else if (choice == 3) {
            vehiclePtr = new Car(rating);
        }
        return vehiclePtr;
    }

    // Polymorphic fare calculation and session statistics tracking
    double processRide(Vehicle* vehiclePtr, double distanceKm, bool isPeakHour, bool acOn) {
        if (vehiclePtr == NULL) {
            cout << "Error: Could not create vehicle instance.\n";
            return 0.0;
        }

        double fare = vehiclePtr->calculateFare(distanceKm, isPeakHour, acOn);
        totalRidesProcessed++;
        totalFareCollected += fare;
        return fare;
    }

    // Safely deallocate heap memory and reset pointer to NULL
    void destroyVehicle(Vehicle*& vehiclePtr) {
        if (vehiclePtr != NULL) {
            delete vehiclePtr;
            vehiclePtr = NULL;
        }
    }

    void showSessionSummary() const {
        cout << fixed << setprecision(2);
        cout << "\n========== RIDE ENGINE SUMMARY ==========\n";
        cout << "Total Rides Processed : " << totalRidesProcessed << "\n";
        cout << "Total Revenue         : PKR " << totalFareCollected << "\n";
        cout << "=========================================\n";
    }
};
