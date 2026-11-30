#include "CoinDetector.h"


CoinDetector::CoinDetector(double dp, double minDist,
						   double param1, double param2,
						   int minRadius, int maxRadius)
	: dp_(dp), minDist_(minDist), param1_(param1), param2_(param2),
	minRadius_(minRadius), maxRadius_(maxRadius) 
{

}

std::vector<Coin> CoinDetector::detect(const cv::Mat& image) {
	cv::Mat img;

	int targetWidth = 1000;

	double scale = static_cast<double>(targetWidth) / image.cols;
	cv::resize(image, img, cv::Size(), scale, scale);
	

	cv::Mat gray, blurred;
	cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

	cv::medianBlur(gray, blurred, 7);

	int minRadius = static_cast<int>(img.cols * 0.01);
	int maxRadius = static_cast<int>(img.cols * 0.43);

	std::vector<cv::Vec3f> circles;
	cv::HoughCircles(blurred, circles, cv::HOUGH_GRADIENT, 1,
					 minRadius * 6.0, 100, 85, minRadius, maxRadius);

	std::vector<Coin> result;
	result.reserve(circles.size());

	double invScale = 1.0 / scale;
	for (const auto& c: circles) {
		result.emplace_back(c[0] * invScale, c[1] * invScale, c[2] * invScale);
	}
	
	

	return result;
}

void CoinDetector::drawDetections(cv::Mat& image, const std::vector<Coin>& detections) {
	for (const auto& d : detections) {
		cv::circle(image, cv::Point(cvRound(d.x), cvRound(d.y)),
				   cvRound(d.radius), cv::Scalar(0, 0, 255), 2);
		cv::circle(image, cv::Point(cvRound(d.x), cvRound(d.y)),
				   5, cv::Scalar(255, 0, 0), -1);
	}
}

void CoinDetector::filterOutliers(std::vector<Coin>& dets) {
	if (dets.empty()) return;

	std::vector<float> radii;
	radii.reserve(dets.size());
	for (const auto& d : dets) { 
		radii.push_back(d.radius); 
	}
	
	size_t mid = radii.size() / 2;
	std::nth_element(radii.begin(), radii.begin() + mid, radii.end());

	float median = radii[mid];
	float lower_thresh = median * 0.60f;
	float upper_thresh = median * 1.40f;

	dets.erase(std::remove_if(dets.begin(), dets.end(), [&](const Coin& d) { 
			return d.radius < lower_thresh || d.radius > upper_thresh; 
		}),
		dets.end());
}