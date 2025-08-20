#pragma once

#include <string>

class Car {
public:
    explicit Car(std::string id);

    const std::string& id() const noexcept;

    bool hasRpm() const noexcept;
    bool hasEngineLoad() const noexcept;
    bool hasCoolantTemp() const noexcept;
    bool isComplete() const noexcept;

    int rpm() const;
    int engineLoadPercent() const;
    int coolantTempC() const;

    void setRpm(int rpm);
    void setEngineLoadPercent(int load);
    void setCoolantTempC(int tempC);

private:
    std::string id_;
    int rpm_ = 0;
    int engineLoadPercent_ = 0;
    int coolantTempC_ = 0;
    bool hasRpm_ = false;
    bool hasEngineLoad_ = false;
    bool hasCoolantTemp_ = false;
};


