#pragma once

#include <vector>
#include <string>

#include "Types.h"


struct Metrics {
	int TP = 0, FP = 0, FN = 0;
	double precision = 0.0, recall = 0.0, f1 = 0.0;

};

class PerformanceEvaluator {
public:
	Metrics evaluate(const std::vector<Coin>& pred,
		const std::vector<Coin>& gt,
		double iouThreshold = 0.65);

	void printReport(const Metrics& m, const std::string& datasetName = "");
};