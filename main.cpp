#include <opencv2/core.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <map>

#include "CoinDetector.h"
#include "ReportGenerator.h"
#include "PerformanceEvaluator.h"
#include "FileUtils.h"


void printUsage() {
	std::cout << "Instructions:\n";
	std::cout << "1. Coin detection: CoinDetector.exe <path_to_file_or_folder>\n";
	std::cout << "2. Evaluation of quality metrics: CoinDetector.exe --evaluate <path_to_file_with_true_coordinates> <path_to_file_with_predictions\n";
}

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
		printUsage();
		return -1;
	}

	std::string firstArg = argv[1];

	// ==========================================
	// Evaluation of metrics
	// ==========================================
	if (firstArg == "--evaluate") {
		if (argc < 4) {
			std::cerr << "Error: for evaluation of quality metrics two paths are expected (True coordinates and predictions).\n";
			return -1;
		}

		std::string gtPath = argv[2];
		std::string predPath = argv[3];

		std::cout << "Loading and processing the reference data " << gtPath << "\n";
		auto gt = FileUtils::LoadCoinsFromTxt(gtPath);

		std::cout << "Loading and processing the predictet data " << predPath << "\n";
		auto pred = FileUtils::LoadCoinsFromTxt(predPath);

		if (gt.empty() || pred.empty()) {
			std::cerr << "Error: one of files is empty or has incorrect data.\n";
			return -1;
		}

		PerformanceEvaluator evaluator;
		int totalTP = 0, totalFP = 0, totalFN = 0;

		for (const auto& gtPair : gt) {
			std::string imgName = gtPair.first;
			auto gtCoins = gtPair.second;

			std::vector<Coin> predCoins;

			if (pred.find(imgName) != pred.end()) {
				predCoins = pred[imgName];
			}

			Metrics m = evaluator.evaluate(predCoins, gtCoins, 0.65);

			totalTP += m.TP;
			totalFP += m.FP;
			totalFN += m.FN;

			std::cout << "[" << imgName << "] TP: " << m.TP;
			std::cout << ", FP: " << m.FP << ", FN: " << m.FN << "\n";
		}

		Metrics totalM;

		totalM.TP = totalTP; totalM.FP = totalFP; totalM.FN = totalFN;
		totalM.precision = (totalTP + totalFP) ? static_cast<double>(totalTP) / (totalTP + totalFP) : 0.0;
		totalM.recall = (totalTP + totalFN) ? static_cast<double>(totalTP) / (totalTP + totalFN) : 0.0;

		if (totalM.precision + totalM.recall > 0) {
			totalM.f1 = 2 * ((totalM.precision * totalM.recall) / (totalM.precision + totalM.recall));
		}

		std::cout << "/n";
		evaluator.printReport(totalM, "Evaluation Results");

		return 0;
	}


	// ==========================================
	// Detection
	// ==========================================
	std::string inputPath = firstArg;
	std::string searchPattern = inputPath;

	if (inputPath.find(".png") == std::string::npos &&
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
	std::map<std::string, std::vector<Coin>> allPredictions;

	auto totalNumber = 0;

	for (const auto& imgPath : imgPaths) {
		cv::Mat img = cv::imread(imgPath);
		if (img.empty()) continue;

		std::string filename = getFileName(imgPath);

		auto dets = detector.detect(img);
		detector.filterOutliers(dets);

		allPredictions[filename] = dets;

		ReportGenerator::printToConsole(dets, filename);

		detector.drawDetections(img, dets);
		std::string outImgPath = outDir + "result_" + filename + ".png";
		cv::imwrite(outImgPath, img);

		cv::imshow("Result", img);
		cv::waitKey(0);

		totalNumber += dets.size();
	}

	ReportGenerator::saveBatchToFile(allPredictions, outDir + "predictions.txt");

	std::cout << "\nProcessing finished. Report and images are saved.\n";
	std::cout << "\nTotal number of predicted coins " << totalNumber << "\n";

	return 0;
}

 