#include <fstream>
#include <iostream>
#include <cstdio>

#include "FileUtils.h"


std::vector<Coin> FileUtils::LoadCoinsFromTxt(const std::string& filepath) {
	std::vector<Coin> coins;
	std::ifstream file(filepath);

	if (!file.is_open()) {
		std::cerr << "Error: unable to open the file " << filepath << "\n";
		return coins;
	}

	std::string line;

	std::getline(file, line);

	while (std::getline(file, line)) {
		float x, y, r;
		if (sscanf(line.c_str(), "x = %f; y = %f; radius = %f", &x, &y, &r) == 3) {
			coins.emplace_back(x, y, r);
		}
	}
	
	return coins;
}