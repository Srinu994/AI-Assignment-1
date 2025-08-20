#include <cassert>
#include <iostream>
#include <fstream>
#include "Diagnostic.h"
#include "Car.h"
#include "GarageMonitor.h"

// Helper to build a car with all three diagnostics
static Car makeCar(const std::string& id, double rpm, double load, double temp) {
    Car c(id);
    c.addDiagnostic(Diagnostic(id + "_RPM", Diagnostic::TYPE_RPM, rpm));
    c.addDiagnostic(Diagnostic(id + "_EngineLoad", Diagnostic::TYPE_ENGINE_LOAD, load));
    c.addDiagnostic(Diagnostic(id + "_CoolantTemp", Diagnostic::TYPE_COOLANT_TEMP, temp));
    return c;
}

void testCarSevereStress() {
    std::cout << "Running testCarSevereStress..." << std::endl;
    Car c = makeCar("T1", 6500, 95, 120);
    double score = c.getPerformanceScore(); // should be < 40
    assert(score < 40.0);
    GarageMonitor gm;
    gm.cars.push_back(c);
    (void)gm.aggregateGarageHealth(); // should print Severe Engine Stress
    std::cout << "PASS" << std::endl;
}

void testSensorFailure() {
    std::cout << "Running testSensorFailure..." << std::endl;
    Car c("T2");
    c.addDiagnostic(Diagnostic("T2_RPM", Diagnostic::TYPE_RPM, 2000));
    c.addDiagnostic(Diagnostic("T2_Load", Diagnostic::TYPE_ENGINE_LOAD, 50));
    assert(!c.hasAllRequiredDiagnostics());
    double score = c.getPerformanceScore(); // should print Sensor Failure Detected and return 0
    assert(score == 0.0);
    std::cout << "PASS" << std::endl;
}

void testGarageAverageScore() {
    std::cout << "Running testGarageAverageScore..." << std::endl;
    Car c1 = makeCar("A", 2000, 20, 90); // score = 70
    Car c2 = makeCar("B", 3000, 80, 90); // score = 30
    GarageMonitor gm;
    gm.cars.push_back(c1);
    gm.cars.push_back(c2);
    double avg = gm.aggregateGarageHealth();
    assert(avg == 50.0);
    std::cout << "PASS" << std::endl;
}

void testBoundaryExactly40() {
    std::cout << "Running testBoundaryExactly40..." << std::endl;
    Car c = makeCar("T3", 2000, 80, 90); // score = 40 exactly
    double score = c.getPerformanceScore();
    assert(score == 40.0);
    GarageMonitor gm;
    gm.cars.push_back(c);
    (void)gm.aggregateGarageHealth(); // should NOT print Severe Engine Stress
    std::cout << "PASS" << std::endl;
}

void testEmptyCSVThrows() {
    std::cout << "Running testEmptyCSVThrows..." << std::endl;
    const std::string fname = "empty.csv";
    // Create an empty file
    {
        std::ofstream ofs(fname, std::ios::trunc);
    }
    GarageMonitor gm;
    bool threw = false;
    try {
        gm.loadFromCSV(fname);
    } catch (...) {
        threw = true;
    }
    assert(threw);
    std::cout << "PASS" << std::endl;
}

int main() {
    testCarSevereStress();
    testSensorFailure();
    testGarageAverageScore();
    testBoundaryExactly40();
    testEmptyCSVThrows();
    std::cout << "All tests completed." << std::endl;
    return 0;
}
