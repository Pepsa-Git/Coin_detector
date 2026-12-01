#include <cmath>
#include <algorithm>
#include <iostream>
#include <opencv2/core.hpp>

#include "PerformanceEvaluator.h"


double calculateIoU(const Coin& pred, const Coin& gt) {
	cv::Rect rectPred(
		cvRound(pred.x - pred.radius),
		cvRound(pred.y - pred.radius),
		cvRound(pred.radius * 2),
		cvRound(pred.radius * 2)
	);

	cv::Rect rectGt(
		cvRound(gt.x - gt.radius),
		cvRound(gt.y - gt.radius),
		cvRound(gt.radius * 2),
		cvRound(gt.radius * 2)
	);

	cv::Rect intersection = rectPred & rectGt;

	double intersectionArea = intersection.area();
	if (intersectionArea == 0) return 0.0;

	double unionArea = rectPred.area() + rectGt.area() - intersectionArea;

	return intersectionArea / unionArea;
}

Metrics PerformanceEvaluator::evaluate(const std::vector<Coin>& pred,
	const std::vector<Coin>& gt, double iouThreshold) {

	Metrics m;
	std::vector<bool> gtMatched(gt.size(), false);

	for (const auto& p : pred) {
		double bestIoU = 0.0;
		int bestIdx = -1;

		for (size_t i = 0; i < gt.size(); ++i) {
			if (gtMatched[i]) continue;
			double iou = calculateIoU(p, gt[i]);

			if (iou >= iouThreshold && iou > bestIoU) {
				bestIoU = iou;
				bestIdx = static_cast<int>(i);
			}
		}

		if (bestIdx >= 0) {
			gtMatched[bestIdx] = true;
			m.TP++;
		}
		else {
			m.FP++;
		}
	}

	for (bool matched : gtMatched) if (!matched) m.FN++;
	
	m.precision = (m.TP + m.FP) ? static_cast<double>(m.TP) / (m.TP + m.FP) : 0.0;
	m.recall = (m.TP + m.FN) ? static_cast<double>(m.TP) / (m.TP + m.FN) : 0.0;

	if (m.precision + m.recall > 0) {
		m.f1 = 2 * ((m.precision * m.recall) / (m.precision + m.recall));
	}
	
	return m;
}

void PerformanceEvaluator::printReport(const Metrics& m, const std::string& datasetName) {
	std::cout << "\n--- " << datasetName << " ---\n";
	std::cout << "TP: " << m.TP << ", FP: " << m.FP << ", FN: " << m.FN << "\n";
	std::cout << "Precision: " << (m.precision * 100) << "%\n";
	std::cout << "Recall: " << (m.recall * 100) << "%\n";
	std::cout << "F1-score: " << (m.f1 * 100) << "%\n";
}