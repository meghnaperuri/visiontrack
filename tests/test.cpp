#include "motion.hpp"
#include <opencv2/imgproc.hpp>
#include <iostream>
int main(){
    MotionDetector d;
    cv::Mat blank=cv::Mat::zeros(200,200,CV_8UC3);
    if(!d.detect(blank).empty() || !d.detect(blank).empty()) return 1;
    cv::Mat changed=blank.clone();
    cv::rectangle(changed,{50,50,60,60},{255,255,255},cv::FILLED);
    auto boxes=d.detect(changed);
    if(boxes.empty() || !(boxes[0]&cv::Rect(50,50,60,60)).area()) return 2;
    if(!d.detect(changed).empty()) return 3;
    std::cout<<"Motion detection tests passed\n";
}
