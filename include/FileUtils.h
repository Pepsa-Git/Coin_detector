#pragma once

#include <string>
#include <vector>

#include "Types.h"


namespace FileUtils {
	std::vector<Coin> LoadCoinsFromTxt(const std::string& filepath);
}