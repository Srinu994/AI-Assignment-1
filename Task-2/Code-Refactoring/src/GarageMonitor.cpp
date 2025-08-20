#include "GarageMonitor.h"
#include "Car.h"
#include "Diagnostic.h"

#include <algorithm>
#include <cctype>
#include <iosfwd>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>

GarageMonitor::GarageMonitor(Diagnostic diagnostic) : diagnostic_(std::move(diagnostic)) {}

void GarageMonitor::loadFromCsv(std::istream& in, std::ostream& errorOut) {
    std::unordered_map<std::string, Car> idToCar;

    std::string line;
    std::size_t lineNumber = 0;
    std::size_t nonEmptyLines = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        std::string noBom = stripBomIfPresent(line);
        std::string trimmed = trim(noBom);
        if (trimmed.empty()) {
            continue;
        }
        ++nonEmptyLines;

        std::vector<std::string> tokens = splitCsv(trimmed);
        if (tokens.size() != 3) {
            errorOut << "Malformed row at line " << lineNumber << ": expected 3 columns" << '\n';
            continue;
        }

        std::string carId = trim(tokens[0]);
        std::string metric = toUpper(trim(tokens[1]));
        std::string valueStr = trim(tokens[2]);

        if (carId.empty()) {
            errorOut << "Malformed row at line " << lineNumber << ": empty CarId" << '\n';
            continue;
        }

        int value;
        if (!parseIntStrict(valueStr, value)) {
            errorOut << "Malformed row at line " << lineNumber << ": value is not an integer" << '\n';
            continue;
        }

        try {
            Car& car = getOrCreateCar(idToCar, carId);
            if (metric == "RPM") {
                car.setRpm(value);
            } else if (metric == "ENGINELOAD") {
                car.setEngineLoadPercent(value);
            } else if (metric == "COOLANTTEMP") {
                car.setCoolantTempC(value);
            } else {
                errorOut << "Malformed row at line " << lineNumber << ": unknown metric '" << tokens[1] << "'" << '\n';
                continue;
            }
        } catch (const std::exception& ex) {
            errorOut << "Invalid data at line " << lineNumber << ": " << ex.what() << '\n';
            continue;
        }
    }

    if (nonEmptyLines == 0) {
        throw std::runtime_error("Empty input file");
    }

    cars_.clear();
    cars_.reserve(idToCar.size());
    for (auto& entry : idToCar) {
        cars_.push_back(std::move(entry.second));
    }
    std::sort(cars_.begin(), cars_.end(), [](const Car& a, const Car& b) { return a.id() < b.id(); });
}

void GarageMonitor::evaluateAndReport(std::ostream& out) const {
    for (const auto& car : cars_) {
        int score = 0;
        bool ok = diagnostic_.computeScore(car, score);
        if (!ok) {
            out << "Car " << car.id() << ": Sensor Failure Detected" << '\n';
            continue;
        }
        out << "Car " << car.id() << " score=" << score << '\n';
        if (diagnostic_.isAlert(score)) {
            out << "ALERT: Severe Engine Stress" << '\n';
        }
    }
}

const std::vector<Car>& GarageMonitor::cars() const noexcept { return cars_; }

std::string GarageMonitor::trim(const std::string& s) {
    std::size_t first = 0;
    while (first < s.size() && std::isspace(static_cast<unsigned char>(s[first])) != 0) {
        ++first;
    }
    if (first == s.size()) {
        return std::string();
    }
    std::size_t last = s.size() - 1;
    while (last > first && std::isspace(static_cast<unsigned char>(s[last])) != 0) {
        --last;
    }
    return s.substr(first, last - first + 1);
}

std::string GarageMonitor::toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

std::vector<std::string> GarageMonitor::splitCsv(const std::string& line) {
    std::vector<std::string> tokens;
    std::string current;
    std::istringstream ss(line);
    while (std::getline(ss, current, ',')) {
        tokens.push_back(current);
    }
    return tokens;
}

bool GarageMonitor::parseIntStrict(const std::string& s, int& out) {
    if (s.empty()) {
        return false;
    }
    std::size_t pos = 0;
    try {
        long long value = std::stoll(s, &pos, 10);
        if (pos != s.size()) {
            return false;
        }
        if (value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max()) {
            return false;
        }
        out = static_cast<int>(value);
        return true;
    } catch (...) {
        return false;
    }
}

Car& GarageMonitor::getOrCreateCar(std::unordered_map<std::string, Car>& idToCar, const std::string& id) {
    auto it = idToCar.find(id);
    if (it == idToCar.end()) {
        auto emplaceResult = idToCar.emplace(id, Car(id));
        return emplaceResult.first->second;
    }
    return it->second;
}

std::string GarageMonitor::stripBomIfPresent(const std::string& s) {
    if (s.size() >= 3 && static_cast<unsigned char>(s[0]) == 0xEF && static_cast<unsigned char>(s[1]) == 0xBB && static_cast<unsigned char>(s[2]) == 0xBF) {
        return s.substr(3);
    }
    return s;
}


