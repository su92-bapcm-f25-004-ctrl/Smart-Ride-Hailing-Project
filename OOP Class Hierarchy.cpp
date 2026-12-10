#include <iostream>
#include <iomanip>
#include <string>
#include <cstddef>

using namespace std;
class Vehicle {
protected:
    string vehicleType;
    double baseFare;
    double perKmRate;
    double driverRating;

public:
    // Constructor: Initializes vehicle info and validates driverRating
    Vehicle(string type, double base, double rate, double rating) {
        vehicleType = type;
        baseFare = base;
        perKmRate = rate;
        driverRating = 5.0; // Safe default rating
        setDriverRating(rating);
    }

    // Virtual destructor for safe polymorphic cleanup
    virtual ~Vehicle() {}

    // Encapsulation: Only allows ratings between 0.0 and 5.0
    void setDriverRating(double rating) {
        if (rating >= 0.0 && rating <= 5.0) {
            driverRating = rating;
        } else {
            cout << "Invalid rating! Rating must be between 0.0 and 5.0. Default 5.0 set.\n";
            driverRating = 5.0;
        }
    }

    // Getter methods to read protected data safely
    double getDriverRating() const {
        return driverRating;
    }

    string getVehicleType() const {
        return vehicleType;
    }

    double getBaseFare() const {
        return baseFare;
    }

    double getPerKmRate() const {
        return perKmRate;
    }

    // Abstraction + Polymorphism: Every vehicle defines its own fare formula
    virtual double calculateFare(double distanceKm, bool isPeakHour, bool acOn) const = 0;

    // Helper to display fare breakdown on the receipt
    virtual void showFareDetails(double distanceKm, bool isPeakHour, bool acOn, double totalFare) const {
        cout << fixed << setprecision(2);
        cout << "Vehicle Type    : " << vehicleType << "\n";
        cout << "Driver Rating   : " << driverRating << " / 5.0\n";
        cout << "Distance        : " << distanceKm << " km\n";
        cout << "Base Fare       : PKR " << baseFare << "\n";
        cout << "Per Km Rate     : PKR " << perKmRate << "\n";
        cout << "Peak Hour       : " << (isPeakHour ? "Yes (1.3x Surge)" : "No (Normal)") << "\n";
        if (vehicleType == "Car") {
            cout << "AC Comfort      : " << (acOn ? "Enabled" : "Disabled") << "\n";
        }
        cout << "Total Fare      : PKR " << totalFare << "\n";
    }
};

// Derived Class 1: Bike
class Bike : public Vehicle {
public:
    // Base: PKR 60 | Per KM: PKR 20 (practical for ~PKR 315/L fuel + maintenance)
    Bike(double rating) : Vehicle("Bike", 60.0, 20.0, rating) {}

    double calculateFare(double distanceKm, bool isPeakHour, bool acOn) const {
        (void)acOn; // Bikes do not have an AC option
        double distanceCharge = distanceKm * perKmRate;
        double total = baseFare + distanceCharge;

        if (isPeakHour) {
            // Base peak surge is 1.3x (+0.30 extra), Bike gets 0.75x reduced surge impact
            double reducedExtraSurge = 0.30 * 0.75; // 0.225
            double effectiveMultiplier = 1.0 + reducedExtraSurge; // 1.225x
            total = total * effectiveMultiplier;
        }
        return total;
    }

    void showFareDetails(double distanceKm, bool isPeakHour, bool acOn, double totalFare) const {
        Vehicle::showFareDetails(distanceKm, isPeakHour, acOn, totalFare);
        if (isPeakHour) {
            cout << "Surge Note      : Bike receives 0.75x reduced peak surge impact (1.225x).\n";
        }
    }
};

// Derived Class 2: Rickshaw
class Rickshaw : public Vehicle {
public:
    // Base: PKR 120 | Per KM: PKR 35
    Rickshaw(double rating) : Vehicle("Rickshaw", 120.0, 35.0, rating) {}

    double calculateFare(double distanceKm, bool isPeakHour, bool acOn) const {
        (void)acOn; // Rickshaws do not have an AC option
        double distanceCharge = distanceKm * perKmRate;
        double total = baseFare + distanceCharge;

        if (isPeakHour) {
            total = total * 1.30; // Full 1.3x peak-hour surge
        }
        return total;
    }
};

// Derived Class 3: Car
class Car : public Vehicle {
public:
    // Base: PKR 250 | Per KM: PKR 60 + Optional AC comfort charge
    Car(double rating) : Vehicle("Car", 250.0, 60.0, rating) {}

    double calculateFare(double distanceKm, bool isPeakHour, bool acOn) const {
        double distanceCharge = distanceKm * perKmRate;
        double total = baseFare + distanceCharge;

        if (acOn) {
            double acFlatFee = 80.0;
            double acPerKmCharge = distanceKm * 12.0;
            total = total + acFlatFee + acPerKmCharge; // Car AC comfort charge
        }

        if (isPeakHour) {
            total = total * 1.30; // Full 1.3x peak-hour surge
        }
        return total;
    }
};
