#include "Car.h"
#include <iostream>
#include <cmath>

Car::Car(const std::string& carId) : carId(carId) {}

void Car::addDiagnostic(const Diagnostic& diag) {
    auto it = diagnostics.find(diag.type);
    if (it == diagnostics.end()) {
        diagnostics.emplace(diag.type, diag);
    } else {
        it->second = diag;
    }
}

bool Car::hasAllRequiredDiagnostics() const {
    return diagnostics.count(Diagnostic::TYPE_RPM) &&
           diagnostics.count(Diagnostic::TYPE_ENGINE_LOAD) &&
           diagnostics.count(Diagnostic::TYPE_COOLANT_TEMP);
}

double Car::getPerformanceScore() const {
    if (!hasAllRequiredDiagnostics()) {
        std::cout << "Sensor Failure Detected for Car: " << carId << std::endl;
        return 0.0;
    }
    double rpm = diagnostics.at(Diagnostic::TYPE_RPM).value;
    double engineLoad = diagnostics.at(Diagnostic::TYPE_ENGINE_LOAD).value;
    double coolantTemp = diagnostics.at(Diagnostic::TYPE_COOLANT_TEMP).value;
    double score = 100 - (rpm/100 + engineLoad*0.5 + (coolantTemp-90)*2);
    return std::round(score * 100) / 100.0; // round to 2 decimals
}

void Car::printDiagnostics() const {
    std::cout << "Car ID: " << carId << std::endl;
    for (const auto& pair : diagnostics) {
        std::cout << "  Type: " << pair.second.type << ", Value: " << pair.second.value << std::endl;
    }
    double score = getPerformanceScore();
    std::cout << "  Performance Score: " << score << std::endl;
}
