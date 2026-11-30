#pragma once

#include <vector>
#include <string>
#include <map>

#include "Types.h"


class ReportGenerator {
public:
	static void printToConsole(const std::vector<Coin>& coins, const std::string& imgName);

	static void saveBatchToFile(const std::map<std::string, std::vector<Coin>>& batchData, const std::string& outputPath);

	static void saveToFile(const std::vector<Coin>& coins, const std::string& outputPath);
};