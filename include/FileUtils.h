#pragma once

#include <string>
#include <vector>
#include <map>

#include "Types.h"


namespace FileUtils {
	std::map<std::string, std::vector<Coin>> LoadCoinsFromTxt(const std::string& filepath);
}