#pragma once
#include<iostream>
#include<vector>
#include<opencv2/opencv.hpp>

// 灯条检测器
// 从输入图像中检测所有灯条，并用几何结构表示
// 同时判断颜色以判断是否是敌人灯条
class LightBarDetector {
public:
    //构造函数和对外界获取图片进行的处理的detect函数
    //无参构造函数
    LightBarDetector(const std::string& enemyColor = "blue");
    //将preprocess预处理完的图像进行通道分离，检测图片中物体的外界轮廓
    //然后调用isValidBar函数，将灯条的外界旋转矩形添加到
    //存储旋转矩形的RotatedRect向量中并返回
    std::vector<cv::RotatedRect> detect(const cv::Mat& frame);
private:
    //设置二值化阈值，默认为100
    int binaryThreshold = 100;
    //设置敌方装甲灯条颜色
    std::string enemyColor;

    //服务于detect函数的两个函数preprocess和isValidBar
    //preprocess对图像进行预处理(二值化，膨化腐蚀等像太学操作)并返回预处理完的图像
    cv::Mat preprocess(const cv::Mat& frame);
    //判断图片中检测完轮廓的物体是否是真正要检测的灯条
    bool isValidBar(const cv::RotatedRect& rect);

};