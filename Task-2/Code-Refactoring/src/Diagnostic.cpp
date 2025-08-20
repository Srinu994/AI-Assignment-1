#include "Diagnostic.h"
#include "Car.h"
#include <stdexcept>

Diagnostic::Diagnostic(Weights weights) : weights_(weights) {
    if (weights_.rpmDivisor <= 0.0) {
        throw std::invalid_argument("rpmDivisor must be > 0");
    }
    if (weights_.baseScore < 0) {
        throw std::invalid_argument("baseScore must be >= 0");
    }
}

bool Diagnostic::computeScore(const Car& car, int& outScore) const {
    if (!car.isComplete()) {
        return false;
    }
    double penaltyRpm = static_cast<double>(car.rpm()) / weights_.rpmDivisor;
    double penaltyLoad = static_cast<double>(car.engineLoadPercent()) * weights_.loadWeight;
    double penaltyTemp = static_cast<double>(car.coolantTempC() - weights_.tempBaselineC) * weights_.tempWeight;
    double raw = static_cast<double>(weights_.baseScore) - (penaltyRpm + penaltyLoad + penaltyTemp);
    outScore = static_cast<int>(raw);
    return true;
}

bool Diagnostic::isAlert(int score) const noexcept { return score < weights_.alertThreshold; }

const Diagnostic::Weights& Diagnostic::weights() const noexcept { return weights_; }


