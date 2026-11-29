#include <iostream>
#include <fstream>
#include <opencv2/core.hpp>

#include "ReportGenerator.h"


void ReportGenerator::printToConsole(const std::vector<Coin>& coins, const std::string& imgName) {
	std::cout << "\n--- Result for: " << imgName << "---\n";
	std::cout << "Number of coins: " << coins.size() << "\n";
	for (const auto& c : coins) {
		std::cout << "x = " << cvRound(c.x)
			<< "; y = " << cvRound(c.y)
			<< "; radius = " << cvRound(c.radius) << "\n";
	}
}

void ReportGenerator::saveToFile(const std::vector<Coin>& coins, const std::string& outputPath) {
	std::ofstream outFile(outputPath);
	if (!outFile.is_open()) {
		std::cerr << "Error: failed to create the file" << outputPath << "\n";
		return;
	}

	outFile << "Number of coins: " << coins.size() << "\n";
	for (const auto& c : coins) {
		outFile << "x = " << cvRound(c.x)
			<< "; y = " << cvRound(c.y)
			<< "; radius = " << cvRound(c.radius) << "\n";
	}
	outFile.close();
}