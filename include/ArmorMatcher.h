#pragma once
#include<iostream>
#include<opencv2/opencv.hpp>
#include<vector>

//结构体：装甲板
struct Armor {
    //两侧灯条
    cv::RotatedRect leftBar, rightBar;
    //数字区域
    cv::Mat roi;
    //数字区域中间
    cv::Point2f center;
    //区分大小装甲板
    bool islarge = false;
};

// 将灯条配对成装甲板
class ArmorMatcher {
public:
    //循环输入灯条，调用isPair函数判断匹配，
    //将匹配的灯条封装在一个装甲板上存储到Armor的向量中返回
    std::vector<Armor> match(const cv::Mat& frame, const std::vector<cv::RotatedRect>& bars);
private:
    //判断传入的两个灯条外接矩形是否可以组成一对。
    bool isPair(const cv::RotatedRect& left, const cv::RotatedRect& right, const cv::Mat& frame, cv::Mat& outroi, bool& islarge);
    //服务于isPair函数，判断两个灯条之间的角度差是否合理
    float calcAngleDiff(float a1, float a2);
};