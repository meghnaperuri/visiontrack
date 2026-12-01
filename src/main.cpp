#include "motion.hpp"
#include <opencv2/highgui.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/imgproc.hpp>
#include <chrono>
#include <iostream>
#include <string>
int main(int argc,char** argv) {
    if(argc>2 || (argc==2 && std::string(argv[1])=="--help")) { std::cout<<"Usage: visiontrack [video-file]\nNo argument opens camera 0. Press q to quit.\n"; return argc>2?1:0; }
    cv::VideoCapture capture;
    if(argc==2) capture.open(argv[1]); else capture.open(0);
    if(!capture.isOpened()) { std::cerr<<"Cannot open input; check camera permissions or video path.\n"; return 1; }
    MotionDetector detector;
    cv::Mat frame;
    while(capture.read(frame)) {
        auto start=std::chrono::steady_clock::now();
        auto boxes=detector.detect(frame);
        for(const auto& box:boxes) cv::rectangle(frame,box,{0,255,0},2);
        auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        cv::putText(frame,"Motion regions: "+std::to_string(boxes.size())+" | ms: "+std::to_string(ms),{10,30},cv::FONT_HERSHEY_SIMPLEX,0.55,{0,255,0},1);
        cv::imshow("VisionTrack",frame);
        int key=cv::waitKey(1); if(key=='q'||key==27) break;
    }
    return 0;
}
