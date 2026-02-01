#pragma once
#include<iostream>
#include<opencv2/opencv.hpp>
#include<opencv2/dnn.hpp>

class NumberRecognizer {
public:
    //构造函数
    NumberRecognizer(const std::string& modelPath = "../models/armor_mlp_clean.onnx");
    //输入装甲板roi，识别装甲板上的数字
    std::string recognize(const cv::Mat& roi);
private:
    //模板灰度图像
    cv::dnn::Net net;
};