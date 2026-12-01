#include "motion.hpp"
#include <opencv2/imgproc.hpp>
#include <stdexcept>
std::vector<cv::Rect> MotionDetector::detect(const cv::Mat& frame) {
    if(frame.empty() || frame.type()!=CV_8UC3) throw std::invalid_argument("Expected BGR frame");
    cv::Mat gray, diff, mask;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, gray, {5,5}, 0);
    if(previous.empty() || previous.size()!=gray.size()) { previous=gray; return {}; }
    cv::absdiff(previous, gray, diff);
    previous=gray;
    cv::threshold(diff, mask, 25, 255, cv::THRESH_BINARY);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, cv::getStructuringElement(cv::MORPH_RECT,{5,5}));
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    std::vector<cv::Rect> boxes;
    for(const auto& c: contours) if(cv::contourArea(c)>=minArea) boxes.push_back(cv::boundingRect(c));
    return boxes;
}
