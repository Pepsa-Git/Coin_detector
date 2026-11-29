#pragma once

#include <vector>
#include <string>

#include "Types.h"


class ReportGenerator {
public:
	static void printToConsole(const std::vector<Coin>& coins, const std::string& imgName);

	static void saveToFile(const std::vector<Coin>& coins, const std::string& outputPath);
};