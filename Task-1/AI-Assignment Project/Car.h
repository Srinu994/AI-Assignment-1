#ifndef CAR_H
#define CAR_H
#include <string>
#include <vector>
#include <map>
#include "Diagnostic.h"

// Car class stores diagnostics for a single car
class Car {
public:
    std::string carId;
    std::map<std::string, Diagnostic> diagnostics;

    Car(const std::string& carId);
    void addDiagnostic(const Diagnostic& diag);
    double getPerformanceScore() const;
    bool hasAllRequiredDiagnostics() const;
    void printDiagnostics() const;
};

#endif // CAR_H
