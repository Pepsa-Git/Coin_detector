#include <cmath>
#include <algorithm>
#include <iostream>

#include "PerformanceEvaluator.h"


Metrics PerformanceEvaluator::evaluate(const std::vector<Coin>& pred,
	const std::vector<Coin>& gt, double matchThreshold) {

	Metrics m;
	std::vector<bool> gtMatched(gt.size(), false);

	for (const auto& p : pred) {
		double bestDist = 1e9;
		int bestIdx = -1;

		for (size_t i = 0; i < gt.size(); ++i) {
			if (gtMatched[i]) continue;
			double dx = p.x - gt[i].x, dy = p.y - gt[i].y;
			double dist = std::sqrt(dx * dx + dy * dy);

			if (dist < bestDist && dist < matchThreshold) {
				bestDist = dist;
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