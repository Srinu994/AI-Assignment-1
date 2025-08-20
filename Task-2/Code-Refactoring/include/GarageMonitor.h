#pragma once

#include <iosfwd>
#include <string>
#include <unordered_map>
#include <vector>

#include "Car.h"
#include "Diagnostic.h"

class GarageMonitor {
public:
    explicit GarageMonitor(Diagnostic diagnostic);

    void loadFromCsv(std::istream& in, std::ostream& errorOut);
    void evaluateAndReport(std::ostream& out) const;

    const std::vector<Car>& cars() const noexcept;

private:
    static std::string trim(const std::string& s);
    static std::string toUpper(std::string s);
    static std::vector<std::string> splitCsv(const std::string& line);
    static bool parseIntStrict(const std::string& s, int& out);
    static Car& getOrCreateCar(std::unordered_map<std::string, Car>& idToCar, const std::string& id);
    static std::string stripBomIfPresent(const std::string& s);

    Diagnostic diagnostic_;
    std::vector<Car> cars_;
};


