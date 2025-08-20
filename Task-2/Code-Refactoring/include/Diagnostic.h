#pragma once

class Car;

class Diagnostic {
public:
    struct Weights {
        int baseScore = 100;
        double rpmDivisor = 100.0;
        double loadWeight = 0.5;
        int tempBaselineC = 90;
        double tempWeight = 2.0;
        int alertThreshold = 40;
    };

    Diagnostic() = default;
    explicit Diagnostic(Weights weights);

    bool computeScore(const Car& car, int& outScore) const;
    bool isAlert(int score) const noexcept;
    const Weights& weights() const noexcept;

private:
    Weights weights_{};
};


