#pragma once

#include <opencv2/opencv.hpp>
#include <algorithm>

#include "Types.h"


class CoinDetector {
public:
	CoinDetector(double dp = 1.0, double minDist = 60.0,
				 double param1 = 100.0, double param2 = 85.0,
				 int minRadius = 10, int maxRadius = 430);

	std::vector<Coin> detect(const cv::Mat& image);
	void drawDetections(cv::Mat& image, const std::vector<Coin>& detections);

	void filterOutliers(std::vector<Coin>& dets);

private:
	double dp_, minDist_, param1_, param2_;
	int minRadius_, maxRadius_;
};