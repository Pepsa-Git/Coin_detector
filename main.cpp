#include <opencv2/core.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <iostream>
#include <string>

#include "CoinDetector.h"
#include "ReportGenerator.h"


std::string getFileName(const std::string& fullPath) {
	size_t slashPos = fullPath.find_last_of("/\\");
	std::string filename = (slashPos == std::string::npos) ? fullPath : fullPath.substr(slashPos + 1);

	size_t dotPos = filename.find_last_of(".");
	if (dotPos != std::string::npos) {
		return filename.substr(0, dotPos);
	}
	return filename;
}

int main(int argc, char** argv) {
	if (argc < 2) {
		std::cerr << argv[0] << " <path_to_file_or_folder>\n";
		return -1;
	}

	std::string inputPath = argv[1];
	std::string searchPattern = inputPath;

	if (inputPath.find(".jpg") == std::string::npos &&
		inputPath.find(".jpg") == std::string::npos &&
		inputPath.find(".jpeg") == std::string::npos) {
		
		if (searchPattern.back() != '/' && searchPattern.back() != '\\') {
			searchPattern += "/";
		}
		searchPattern += "*.*";
	}

	std::vector<cv::String> imgPaths;
	cv::glob(searchPattern, imgPaths);

	if (imgPaths.empty()) {
		std::cerr << "No image found in path: " << searchPattern << "\n";
		return -1;
	}

	std::cout << "Files found: " << imgPaths.size() << "\n";

	CoinDetector detector;

	std::string outDir = "../../../data/results/";

	for (const auto& imgPath : imgPaths) {
		cv::Mat img = cv::imread(imgPath);
		if (img.empty()) continue;

		std::string filename = getFileName(imgPath);

		auto dets = detector.detect(img);
		detector.filterOutliers(dets);

		ReportGenerator::printToConsole(dets, filename);
		std::string outTxtPath = outDir + "report_" + filename + ".txt";
		ReportGenerator::saveToFile(dets, outTxtPath);

		detector.drawDetections(img, dets);
		std::string outImgPath = outDir + "result_" + filename + ".png";
		cv::imwrite(outImgPath, img);
	}

	std::cout << "\nProcessing finished. Reports and images are saved.\n";

	return 0;
}

 