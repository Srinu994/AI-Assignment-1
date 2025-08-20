#ifndef DIAGNOSTIC_H
#define DIAGNOSTIC_H
#include <string>

// Diagnostic class represents a single sensor reading
class Diagnostic {
public:
    std::string id;
    std::string type;
    double value;

    // Supported types
    static constexpr const char* TYPE_RPM = "RPM";
    static constexpr const char* TYPE_ENGINE_LOAD = "EngineLoad";
    static constexpr const char* TYPE_COOLANT_TEMP = "CoolantTemp";

    Diagnostic(const std::string& id, const std::string& type, double value);
};

#endif // DIAGNOSTIC_H
