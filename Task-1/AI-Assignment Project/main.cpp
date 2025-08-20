// main.cpp
// Compile with: g++ -std=c++17 -pthread main.cpp Car.cpp Diagnostic.cpp GarageMonitor.cpp -o GarageMonitorApp
// Run with: ./GarageMonitorApp
#include <iostream>
#include <limits>
#include <chrono>
#include "GarageMonitor.h"

void printMenu() {
    std::cout << "\n==== Garage Monitor Menu ====" << std::endl;
    std::cout << "1. Load diagnostics from CSV file" << std::endl;
    std::cout << "2. Display all cars & performance scores" << std::endl;
    std::cout << "3. Run monitoring in single-thread mode" << std::endl;
    std::cout << "4. Run monitoring in multi-thread mode" << std::endl;
    std::cout << "5. Exit" << std::endl;
    std::cout << "Select an option: ";
}

int main() {
    GarageMonitor monitor;
    bool running = true;
    while (running) {
        printMenu();
        int choice;
        std::cin >> choice;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 1 and 5." << std::endl;
            continue;
        }
        try {
            switch (choice) {
                case 1: {
                    std::string filename;
                    std::cout << "Enter CSV filename: ";
                    std::cin >> filename;
                    monitor.loadFromCSV(filename);
                    break;
                }
                case 2:
                    monitor.displayAllCars();
                    break;
                case 3: {
                    int cycles = 5, delayMs = 500;
                    std::cout << "Running single-threaded monitoring...\n";
                    auto start = std::chrono::high_resolution_clock::now();
                    monitor.monitorSingleThreaded(cycles, delayMs);
                    auto end = std::chrono::high_resolution_clock::now();
                    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
                    std::cout << "Single-threaded monitoring took " << duration << " ms." << std::endl;
                    break;
                }
                case 4: {
                    int cycles = 5, delayMs = 500;
                    std::cout << "Running multi-threaded monitoring...\n";
                    auto start = std::chrono::high_resolution_clock::now();
                    monitor.monitorMultiThreaded(cycles, delayMs);
                    auto end = std::chrono::high_resolution_clock::now();
                    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
                    std::cout << "Multi-threaded monitoring took " << duration << " ms." << std::endl;
                    break;
                }
                case 5:
                    running = false;
                    std::cout << "Exiting program." << std::endl;
                    break;
                default:
                    std::cout << "Invalid choice. Please select 1-5." << std::endl;
            }
        } catch (const std::exception& ex) {
            std::cout << "Exception: " << ex.what() << std::endl;
        } catch (...) {
            std::cout << "Unknown error occurred." << std::endl;
        }
    }
    return 0;
}
