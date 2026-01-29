#pragma once
#include<iostream>
#include<opencv2/opencv.hpp>

class NumberRecognizer {
public:
    //构造函数
    NumberRecognizer(const std::string& templateDir = "templates");
    //输入装甲板roi，识别装甲板上的数字
    std::string recognize(const cv::Mat& roi);
private:
    //模板灰度图像
    std::vector<cv::Mat> templates;
    //装甲板上的数字
    std::vector<std::string> labels = {"1", "2", "3", "4", "7"};
    //服务于recognize函数，预处理图片，转灰度，二值化
    cv::Mat preprocessROI(const cv::Mat& roi);
};