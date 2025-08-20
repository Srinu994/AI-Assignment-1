#ifndef GARAGE_MONITOR_H
#define GARAGE_MONITOR_H
#include <vector>
#include <string>
#include <map>
#include "Car.h"

// GarageMonitor manages multiple cars and simulates real-time updates
class GarageMonitor {
public:
    std::vector<Car> cars;

    void loadFromCSV(const std::string& filename);
    void displayAllCars() const;
    void monitorSingleThreaded(int cycles, int delayMs);
    void monitorMultiThreaded(int cycles, int delayMs);
    void simulateDiagnosticUpdate(Car& car);
    double aggregateGarageHealth();
};

#endif // GARAGE_MONITOR_H
