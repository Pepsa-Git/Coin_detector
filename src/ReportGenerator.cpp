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

void ReportGenerator::saveBatchToFile(const std::map<std::string, std::vector<Coin>>& batchData, const std::string& outputPath) {
	std::ofstream outFile(outputPath);
	if (!outFile.is_open()) {
		std::cerr << "Error: failed to create the file" << outputPath << "\n";
		return;
	}

	for (const auto& pair : batchData) {
		const std::string& imgName = pair.first;
		const std::vector<Coin>& coins = pair.second;

		outFile << "___" << imgName << "\n";
		outFile << "Number of coins: " << coins.size() << "\n";

		for (const auto& c : coins) {
			outFile << "x = " << cvRound(c.x)
				<< "; y = " << cvRound(c.y)
				<< "; radius = " << cvRound(c.radius) << "\n";
		}

		outFile << "\n";
	}
	outFile.close();
	std::cout << "Report was successfully created" << outputPath << "\n";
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