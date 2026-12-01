#pragma once
#include <opencv2/core.hpp>
#include <vector>
class MotionDetector {
    cv::Mat previous;
    double minArea;
public:
    explicit MotionDetector(double area = 400): minArea(area) {}
    std::vector<cv::Rect> detect(const cv::Mat& frame);
};
