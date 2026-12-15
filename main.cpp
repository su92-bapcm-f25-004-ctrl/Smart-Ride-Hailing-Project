#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// ==========================================
// 1. SAFI: OOP CLASS HIERARCHY
// ==========================================
class Vehicle {
protected:
    string vehicleType;
    double baseFare;
    double perKmRate;
    double driverRating;

public:
    Vehicle(string type, double base, double perKm, double rating)
        : vehicleType(type), baseFare(base), perKmRate(perKm) {
        setDriverRating(rating);
    }

    virtual ~Vehicle() {}

    void setDriverRating(double rating) {
        if (rating >= 0.0 && rating <= 5.0) {
            driverRating = rating;
        } else {
            driverRating = 5.0;
        }
    }

    string getVehicleType() const { return vehicleType; }
    double getBaseFare() const { return baseFare; }
    double getPerKmRate() const { return perKmRate; }
    double getDriverRating() const { return driverRating; }

    virtual double calculateFare(double distanceKm, bool isPeakHour, bool acOn) const = 0;

    virtual void showFareDetails(double distanceKm, bool isPeakHour, bool acOn, double totalFare) const {
        cout << fixed << setprecision(2);
        cout << "Vehicle Type  : " << vehicleType << "\n";
        cout << "Driver Rating : " << driverRating << " / 5.0\n";
        cout << "Base Fare     : PKR " << baseFare << "\n";
        cout << "Per KM Rate   : PKR " << perKmRate << "\n";
        cout << "Distance      : " << distanceKm << " km\n";
        cout << "Peak Hour     : " << (isPeakHour ? "Yes" : "No") << "\n";
        if (vehicleType == "Car") {
            cout << "AC Status     : " << (acOn ? "On" : "Off") << "\n";
        }
        cout << "Total Fare    : PKR " << totalFare << "\n";
    }
};

class Bike : public Vehicle {
public:
    Bike(double rating)
        : Vehicle("Bike", 60.0, 20.0, rating) {}

    double calculateFare(double distanceKm, bool isPeakHour, bool /*acOn*/) const override {
        double fare = baseFare + (distanceKm * perKmRate);
        if (isPeakHour) {
            fare *= 1.225;
        }
        return fare;
    }

    void showFareDetails(double distanceKm, bool isPeakHour, bool acOn, double totalFare) const override {
        Vehicle::showFareDetails(distanceKm, isPeakHour, acOn, totalFare);
        if (isPeakHour) {
            cout << "Note          : Reduced peak surge (1.225x) applied for Bike.\n";
        }
    }
};

class Rickshaw : public Vehicle {
public:
    Rickshaw(double rating)
        : Vehicle("Rickshaw", 120.0, 35.0, rating) {}

    double calculateFare(double distanceKm, bool isPeakHour, bool /*acOn*/) const override {
        double fare = baseFare + (distanceKm * perKmRate);
        if (isPeakHour) {
            fare *= 1.30;
        }
        return fare;
    }
};

class Car : public Vehicle {
public:
    Car(double rating)
        : Vehicle("Car", 250.0, 60.0, rating) {}

    double calculateFare(double distanceKm, bool isPeakHour, bool acOn) const override {
        double fare = baseFare + (distanceKm * perKmRate);
        if (acOn) {
            fare += 80.0 + (distanceKm * 12.0);
        }
        if (isPeakHour) {
            fare *= 1.30;
        }
        return fare;
    }
};

// ==========================================
// 2. QAMAR: CONSOLE UI
// ==========================================
class ConsoleUI {
public:
    static void showWelcomeBanner() {
        cout << "==========================================\n";
        cout << "      SMART RIDE-HAILING SYSTEM (OOP)     \n";
        cout << "==========================================\n\n";
    }

    static void showExitMessage() {
        cout << "\n==========================================\n";
        cout << "   Thank you for using Smart Ride-Hailing!\n";
        cout << "==========================================\n";
    }

    static void showVehicleMenu() {
        cout << "\n--- Select Vehicle ---\n";
        cout << "1. Bike     (Base: PKR 60  | Per KM: PKR 20)\n";
        cout << "2. Rickshaw (Base: PKR 120 | Per KM: PKR 35)\n";
        cout << "3. Car      (Base: PKR 250 | Per KM: PKR 60 + Optional AC)\n";
    }

    static void printFareReceipt(Vehicle* vehiclePtr, double distanceKm, bool isPeakHour, bool acOn, double totalFare) {
        if (vehiclePtr == nullptr) {
            cout << "Error: Invalid vehicle selection.\n";
            return;
        }
        cout << "\n----------- FARE RECEIPT -----------\n";
        vehiclePtr->showFareDetails(distanceKm, isPeakHour, acOn, totalFare);
        cout << "------------------------------------\n";
    }
};

// ==========================================
// 3. SHAHZAIB: INPUT VALIDATION
// ==========================================
namespace InputValidator {
    void clearInputStream() {
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    }

    int getValidVehicleChoice() {
        int choice;
        while (true) {
            cout << "Enter choice (1-3): ";
            if (cin >> choice && choice >= 1 && choice <= 3) {
                clearInputStream();
                return choice;
            }
            cout << "Invalid input! Please enter a number between 1 and 3.\n";
            clearInputStream();
        }
    }

    double getValidDistance() {
        double distance;
        while (true) {
            cout << "Enter distance in km (0.5 - 500.0): ";
            if (cin >> distance && distance >= 0.5 && distance <= 500.0) {
                clearInputStream();
                return distance;
            }
            cout << "Invalid distance! Enter a value between 0.5 and 500.0 km.\n";
            clearInputStream();
        }
    }

    double getValidDriverRating() {
        double rating;
        while (true) {
            cout << "Enter driver rating (0.0 - 5.0): ";
            if (cin >> rating && rating >= 0.0 && rating <= 5.0) {
                clearInputStream();
                return rating;
            }
            cout << "Invalid rating! Enter a value between 0.0 and 5.0.\n";
            clearInputStream();
        }
    }

    bool getYesNoInput(const string& prompt) {
        char ch;
        while (true) {
            cout << prompt << " (y/n): ";
            if (cin >> ch) {
                clearInputStream();
                if (ch == 'y' || ch == 'Y') return true;
                if (ch == 'n' || ch == 'N') return false;
            } else {
                clearInputStream();
            }
            cout << "Invalid choice! Please enter 'y' or 'n'.\n";
        }
    }
}

// ==========================================
// 4. HUZAIFA: RIDE ENGINE
// ==========================================
class RideEngine {
private:
    int totalRides;
    double totalRevenue;
    double ratingSum;

public:
    RideEngine() : totalRides(0), totalRevenue(0.0), ratingSum(0.0) {}

    Vehicle* createVehicle(int choice, double rating) const {
        switch (choice) {
            case 1:
                return new Bike(rating);
            case 2:
                return new Rickshaw(rating);
            case 3:
                return new Car(rating);
            default:
                return nullptr;
        }
    }

    double processRide(Vehicle* vehiclePtr, double distanceKm, bool isPeakHour, bool acOn) {
        if (vehiclePtr == nullptr) {
            return 0.0;
        }
        double fare = vehiclePtr->calculateFare(distanceKm, isPeakHour, acOn);
        totalRides++;
        totalRevenue += fare;
        ratingSum += vehiclePtr->getDriverRating();
        return fare;
    }

    void destroyVehicle(Vehicle* vehiclePtr) const {
        delete vehiclePtr;
    }

    void showSessionSummary() const {
        cout << "\n=========== SESSION SUMMARY ===========\n";
        cout << fixed << setprecision(2);
        cout << "Total Rides Processed : " << totalRides << "\n";
        cout << "Total Session Revenue : PKR " << totalRevenue << "\n";
        if (totalRides > 0) {
            cout << "Average Driver Rating : " << (ratingSum / totalRides) << " / 5.0\n";
        } else {
            cout << "Average Driver Rating : N/A\n";
        }
        cout << "=======================================\n";
    }
};

// ==========================================
// 5. MAIN ENTRY POINT
// ==========================================
int main() {
    ConsoleUI::showWelcomeBanner();
    RideEngine engine;

    do {
        ConsoleUI::showVehicleMenu();
        int choice = InputValidator::getValidVehicleChoice();
        double distanceKm = InputValidator::getValidDistance();
        double rating = InputValidator::getValidDriverRating();
        bool isPeakHour = InputValidator::getYesNoInput("Is it peak hour?");
        bool acOn = false;

        if (choice == 3) {
            acOn = InputValidator::getYesNoInput("Turn AC on?");
        }

        Vehicle* rideVehicle = engine.createVehicle(choice, rating);
        double totalFare = engine.processRide(rideVehicle, distanceKm, isPeakHour, acOn);
        ConsoleUI::printFareReceipt(rideVehicle, distanceKm, isPeakHour, acOn, totalFare);
        engine.destroyVehicle(rideVehicle);

    } while (InputValidator::getYesNoInput("\nBook another ride?"));

    engine.showSessionSummary();
    ConsoleUI::showExitMessage();

    return 0;
}
