#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
class Vehicle {
protected:
    string vehicleType;
    double baseFare;
    double perKmRate;

private:
    double driverRating; // Encapsulated internal metric (0.0 to 5.0)

public:
    Vehicle(string type, double base, double rate, double rating)
        : vehicleType(type), baseFare(base), perKmRate(rate) {
        setDriverRating(rating);
    }
