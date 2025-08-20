#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Car.h"
#include "Diagnostic.h"
#include "GarageMonitor.h"

int main(int argc, char** argv) {
	std::ios::sync_with_stdio(false);
	try {
		Diagnostic diagnostic;
		GarageMonitor monitor(diagnostic);

		if (argc >= 2) {
			std::ifstream in(argv[1]);
			if (!in.is_open()) {
				std::cerr << "Error: Cannot open file '" << argv[1] << "'" << '\n';
				return 1;
			}
			monitor.loadFromCsv(in, std::cerr);
		} else {
			monitor.loadFromCsv(std::cin, std::cerr);
		}

		monitor.evaluateAndReport(std::cout);
	} catch (const std::exception& ex) {
		std::cerr << "Error: " << ex.what() << '\n';
		return 1;
	}
	return 0;
}


