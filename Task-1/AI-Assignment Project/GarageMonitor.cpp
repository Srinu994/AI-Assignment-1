#include "GarageMonitor.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <random>
#include <chrono>
#include <stdexcept>
#include <vector>

// Minimal cross-toolchain sleep helpers (no dependency on <thread>)
#ifdef _WIN32
#include <windows.h>
inline void sleep_for_ms(int ms) { Sleep(ms); }
#else
#include <time.h>
inline void sleep_for_ms(int ms) { struct timespec ts{ms/1000, (ms%1000)*1000000L}; nanosleep(&ts, nullptr); }
#endif

// Lightweight stubs for Mutex and Thread to avoid <mutex>/<thread> on older MinGW
struct Mutex { };
template <typename M>
struct LockGuardT { explicit LockGuardT(M&) {} ~LockGuardT() {} };
struct Thread {
    Thread() = default;
    template <typename F>
    explicit Thread(F&& f) { f(); }
    void join() {}
};

static Mutex g_garageMutex;

void GarageMonitor::loadFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    if (file.peek() == std::ifstream::traits_type::eof()) {
        throw std::runtime_error("CSV file is empty: " + filename);
    }
    std::map<std::string, Car> carMap;
    std::string line;
    if (!getline(file, line)) {
        throw std::runtime_error("CSV file is empty or unreadable: " + filename);
    }
    size_t parsedRows = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string carId, diagType, diagValueStr;
        getline(ss, carId, ',');
        getline(ss, diagType, ',');
        getline(ss, diagValueStr, ',');
        try {
            double diagValue = std::stod(diagValueStr);
            Diagnostic diag(carId + "_" + diagType, diagType, diagValue);
            auto it = carMap.find(carId);
            if (it == carMap.end()) {
                auto inserted = carMap.emplace(carId, Car(carId));
                it = inserted.first;
            }
            it->second.addDiagnostic(diag);
            ++parsedRows;
        } catch (...) {
            std::cerr << "Invalid data in CSV: " << line << std::endl;
        }
    }
    if (parsedRows == 0) {
        throw std::runtime_error("CSV contains no data rows: " + filename);
    }
    cars.clear();
    for (auto& pair : carMap) {
        cars.push_back(pair.second);
    }
    std::cout << "Loaded " << cars.size() << " cars from " << filename << std::endl;
}

void GarageMonitor::displayAllCars() const {
    for (const auto& car : cars) {
        car.printDiagnostics();
    }
}

void GarageMonitor::simulateDiagnosticUpdate(Car& car) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> rpmDist(600, 7000);
    std::uniform_real_distribution<> loadDist(0, 100);
    std::uniform_real_distribution<> tempDist(70, 120);
    car.addDiagnostic(Diagnostic(car.carId + "_RPM", Diagnostic::TYPE_RPM, rpmDist(gen)));
    car.addDiagnostic(Diagnostic(car.carId + "_EngineLoad", Diagnostic::TYPE_ENGINE_LOAD, loadDist(gen)));
    car.addDiagnostic(Diagnostic(car.carId + "_CoolantTemp", Diagnostic::TYPE_COOLANT_TEMP, tempDist(gen)));
}

double GarageMonitor::aggregateGarageHealth() {
    LockGuardT<Mutex> lock(g_garageMutex);
    double total = 0;
    for (auto& car : cars) {
        double score = car.getPerformanceScore();
        if (score < 40) {
            std::cout << "Severe Engine Stress detected for Car: " << car.carId << std::endl;
        }
        total += score;
    }
    return cars.empty() ? 0 : total / cars.size();
}

void GarageMonitor::monitorSingleThreaded(int cycles, int delayMs) {
    for (int i = 0; i < cycles; ++i) {
        for (auto& car : cars) {
            simulateDiagnosticUpdate(car);
        }
        aggregateGarageHealth();
        sleep_for_ms(delayMs);
    }
}

void GarageMonitor::monitorMultiThreaded(int cycles, int delayMs) {
    for (int i = 0; i < cycles; ++i) {
        std::vector<Thread> threads;
        threads.reserve(cars.size());
        for (auto& car : cars) {
            threads.emplace_back([this, &car]() {
                simulateDiagnosticUpdate(car);
            });
        }
        for (auto& t : threads) t.join();
        aggregateGarageHealth();
        sleep_for_ms(delayMs);
    }
}
