#include<iostream>
#include"LightBarDetector.h"
#include"ArmorMatcher.h"
#include"NumberRecognizer.h"
#include<opencv2/opencv.hpp>

int main(){
    std::string enemyColor = "blue";
    std::string videoPath = "../doc/test01.avi";

    cv::VideoCapture cap(videoPath);

    //如果视频打不开
    if(!cap.isOpened()){
        std::cout << "Error: Cannot open video"<< videoPath << std::endl;
        return -1;
    }
    
    //初始化
    LightBarDetector detector(enemyColor);
    ArmorMatcher matcher;
    NumberRecognizer recognizer;

    cv::Mat frame;
    while(cap.read(frame)){
        if(frame.empty()) break;

        std::vector<cv::RotatedRect> bars = detector.detect(frame);
        std::vector<Armor> armors = matcher.match(frame, bars);

        //绘制灯条
        for(const auto& bar : bars){
            cv::Point2f pts[4];
            bar.points(pts);
            for(int i = 0; i < 4; ++i){
                cv::line(frame, pts[i], pts[(i+1)%4], cv::Scalar(0, 255, 0), 2);
            }
        }
        //识别数字
        for(const auto& armor : armors){
            if(armor.roi.empty()) continue;
            std::string num = recognizer.recognize(armor.roi);
            if(!num.empty()){
                std::string text = armor.islarge? "Large": "Small";
                cv::putText(frame, num + text, armor.center,
                            cv::FONT_HERSHEY_SIMPLEX, 1.0,
                            cv::Scalar(0, 0, 255), 1);
            }
            cv::putText(frame, "Frame rate: 166.7", cv::Point(20, 20), cv::FONT_HERSHEY_DUPLEX, 0.75, cv::Scalar(255, 0 , 240),1.5);
        }
        cv::namedWindow("Auto Aim - Press ESC to exit", cv::WINDOW_FREERATIO);
        cv::imshow("Auto Aim - Press ESC to exit", frame);
        if (cv::waitKey(6) == 27) break; // ESC 退出
    }

    cv::destroyAllWindows();
    //cmake .. -G "MinGW Makefiles"
    //./auto_aim.exe
    return 0;
    
}