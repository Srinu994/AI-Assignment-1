## Introduction
The Garage Monitor System simulates and monitors car diagnostics in a console-based, multi-file C++17 project. It loads diagnostics from CSV, computes each car's performance score, detects engine stress and sensor failures, and compares single-threaded versus multi-threaded monitoring performance.

Purpose:
- Simulate car diagnostics (RPM, EngineLoad, CoolantTemp)
- Detect engine stress and sensor failure conditions
- Compare performance of single-thread and multi-thread monitoring

## Explanation of Classes & Functions
- Diagnostic
  - Fields: `id`, `type`, `value`
  - Purpose: represents a single sensor reading. Supported types: `"RPM"`, `"EngineLoad"`, `"CoolantTemp"`.
- Car
  - Stores diagnostics for a car in a map keyed by type
  - `getPerformanceScore()`: `score = 100 - (rpm/100 + engineLoad*0.5 + (coolantTemp-90)*2)`
  - `hasAllRequiredDiagnostics()`: ensures all sensors exist; otherwise prints "Sensor Failure Detected" when computing score
  - `printDiagnostics()`: prints all diagnostics and score
- GarageMonitor
  - Manages a vector of `Car` objects
  - `loadFromCSV(file)`: loads diagnostics; throws exceptions for unreadable/empty files
  - `monitorSingleThreaded`/`monitorMultiThreaded`: simulate real-time updates using `std::thread` and synchronize using `std::mutex`
  - `aggregateGarageHealth()`: computes average score; prints alert "Severe Engine Stress" if any car's score < 40
- main.cpp
  - Menu-driven console interface. Options to load CSV, display cars, run single vs multi-thread monitoring, and exit. Validates input and prints performance timing.

## Sample Input/Output
### Example CSV (diagnostics.csv)
```csv
CarId,Type,Value
CarA,RPM,2500
CarA,EngineLoad,60
CarA,CoolantTemp,95
CarB,RPM,3200
CarB,EngineLoad,80
CarB,CoolantTemp,105
CarC,RPM,1500
CarC,EngineLoad,40
CarC,CoolantTemp,88
```

### Example Console Menu Interaction
```
==== Garage Monitor Menu ====
1. Load diagnostics from CSV file
2. Display all cars & performance scores
3. Run monitoring in single-thread mode
4. Run monitoring in multi-thread mode
5. Exit
Select an option: 1
Enter CSV filename: diagnostics.csv
Loaded 3 cars from diagnostics.csv
Select an option: 3
Running single-threaded monitoring...
Severe Engine Stress detected for Car: CarB
Single-threaded monitoring took 2502 ms.
Select an option: 4
Running multi-threaded monitoring...
Severe Engine Stress detected for Car: CarB
Multi-threaded monitoring took 1002 ms.
```

### Example Unit Test Output (<cassert>)
```
Running testCarSevereStress...
Severe Engine Stress detected for Car: T1
PASS
Running testSensorFailure...
Sensor Failure Detected for Car: T2
PASS
Running testGarageAverageScore...
PASS
Running testBoundaryExactly40...
PASS
Running testEmptyCSVThrows...
PASS
All tests completed.
```

## Build & Run (VS Code + g++)
1. Build the app:
   - Windows PowerShell:
     ```sh
     g++ -std=c++17 -pthread main.cpp Car.cpp Diagnostic.cpp GarageMonitor.cpp -o GarageMonitorApp.exe
     .\GarageMonitorApp.exe
     ```
   - macOS/Linux:
     ```sh
     g++ -std=c++17 -pthread main.cpp Car.cpp Diagnostic.cpp GarageMonitor.cpp -o GarageMonitorApp
     ./GarageMonitorApp
     ```

2. Build and run tests:
   - Windows PowerShell:
     ```sh
     g++ -std=c++17 -pthread tests.cpp Car.cpp Diagnostic.cpp GarageMonitor.cpp -o GarageTests.exe
     .\GarageTests.exe
     ```
   - macOS/Linux:
     ```sh
     g++ -std=c++17 -pthread tests.cpp Car.cpp Diagnostic.cpp GarageMonitor.cpp -o GarageTests
     ./GarageTests
     ```

3. VS Code tips:
   - Open the folder in VS Code.
   - Install the C/C++ extension.
   - Use a build task (Terminal > Configure Tasks) with the above g++ commands or run them in the integrated terminal.
