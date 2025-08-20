#include "Car.h"
#include <stdexcept>

Car::Car(std::string id) : id_(std::move(id)) {
    if (id_.empty()) {
        throw std::invalid_argument("Car id must not be empty");
    }
}

const std::string& Car::id() const noexcept { return id_; }

bool Car::hasRpm() const noexcept { return hasRpm_; }
bool Car::hasEngineLoad() const noexcept { return hasEngineLoad_; }
bool Car::hasCoolantTemp() const noexcept { return hasCoolantTemp_; }
bool Car::isComplete() const noexcept { return hasRpm_ && hasEngineLoad_ && hasCoolantTemp_; }

int Car::rpm() const { return rpm_; }
int Car::engineLoadPercent() const { return engineLoadPercent_; }
int Car::coolantTempC() const { return coolantTempC_; }

void Car::setRpm(int rpm) {
    if (rpm < 0) {
        throw std::invalid_argument("RPM must be non-negative");
    }
    rpm_ = rpm;
    hasRpm_ = true;
}

void Car::setEngineLoadPercent(int load) {
    if (load < 0 || load > 100) {
        throw std::invalid_argument("Engine load percent must be in [0, 100]");
    }
    engineLoadPercent_ = load;
    hasEngineLoad_ = true;
}

void Car::setCoolantTempC(int tempC) {
    if (tempC < -50 || tempC > 150) {
        throw std::invalid_argument("Coolant temperature (C) must be in plausible range [-50, 150]");
    }
    coolantTempC_ = tempC;
    hasCoolantTemp_ = true;
}


