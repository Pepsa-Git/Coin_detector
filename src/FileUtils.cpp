#include <fstream>
#include <iostream>
#include <cstdio>

#include "FileUtils.h"


std::map<std::string, std::vector<Coin>> FileUtils::LoadCoinsFromTxt(const std::string& filepath) {
	std::map<std::string, std::vector<Coin>> coinsData;
	std::ifstream file(filepath);

	if (!file.is_open()) {
		std::cerr << "Error: unable to open the file " << filepath << "\n";
		return coinsData;
	}

	std::string line;
	std::string currentImageName = "";

	while (std::getline(file, line)) {
		if (line.empty()) continue;

		if (line.rfind("___", 0) == 0) {
			currentImageName = line.substr(2);
			coinsData[currentImageName] = std::vector<Coin>();
		}

		else if (line.rfind("x =", 0) == 0 && !currentImageName.empty()) {
			float x, y, r;
			if (sscanf(line.c_str(), "x = %f; y = %f; radius = %f", &x, &y, &r) == 3) {
				coinsData[currentImageName].emplace_back(x, y, r);
			}
		}
		
	}
	
	return coinsData;
}