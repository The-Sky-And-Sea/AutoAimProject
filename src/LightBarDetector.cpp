#include"LightBarDetector.h"

//构造函数，默认是蓝色
LightBarDetector::LightBarDetector(const std::string& EnemyColor):enemyColor(EnemyColor){}

//服务于detect的两个函数
//预处理图像
cv::Mat LightBarDetector::preprocess(const cv::Mat& frame){
    cv::Mat blur, gray, binary;//滤波图像，灰度图像，二值化图像

    //高斯滤波
    cv::GaussianBlur(frame, blur, cv::Size(5, 5), 0);

    //颜色检测
    cv::Mat HSV, mask;
    cv::cvtColor(blur, HSV, cv::COLOR_BGR2HSV);
    cv::Scalar lower(0, 13, 60);
    cv::Scalar upper(15, 200, 255);

    //cv::Scalar lower(0, 13, 60);
    //cv::Scalar upper(15, 180, 255);

    cv::inRange(HSV, lower, upper, mask);
    /*
    //BGR图片三颜色通道分离
    std::vector<cv::Mat> channels;
    cv::split(frame, channels);
    if(enemyColor == "red"){
        gray = channels[2];//R通道
    }
    else{
        gray = channels[0];//B通道
    }
    */
    

    //灰度图二值化
    //待二值化的图像gray，二值化后的图像binary，二值化阈值（默认100），二值化过程最大值，二值化方法
    cv::threshold(mask, binary, binaryThreshold, 255, cv::THRESH_BINARY);
    //形态学操作，黑帽运算(闭运算，平滑轮廓)，等效于dilute和Erode
    cv::morphologyEx(binary, binary, cv::MORPH_CLOSE, cv::getStructuringElement(cv::MORPH_RECT, {5, 5}));

    return binary;
}

//判断是否是有效的灯条矩形
bool LightBarDetector::isValidBar(const cv::RotatedRect& rect){
    //将旋转矩形的高度和宽度提取出来
    cv::Size size = rect.size;
    //高
    float maxSide = std::max(size.width, size.height);
    //宽
    float minSide = std::min(size.width, size.height);
    //宽度不可能小于0
    if (minSide <= 0) return false;
    //宽高比
    float ratio = maxSide / minSide;
    //像素面积
    float area = size.area();
    //旋转角度
    float angle = rect.angle;
    //图片中灯条矩形应该最小大于30像素面积，小于10000，旋转角度应该不超过30度
    return ratio > 2 && ratio < 5 && area > 100 && area < 10000 && 
            (std::abs(angle) < 15 || std::abs(angle) > 85);
    
}

std::vector<cv::RotatedRect> LightBarDetector::detect(const cv::Mat& frame){
    //处理后的二值化图像
    cv::Mat binary = preprocess(frame);
    //存储灯条矩形
    std::vector<std::vector<cv::Point> > contours;
    //查找二值化图像中所有的轮廓
    cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    //函数将要返回的有效的灯条最小外接矩形
    std::vector<cv::RotatedRect> bars;

    for(const std::vector<cv::Point>& cnt : contours){
        //灯条的轮廓电应该大于等于4个
        if(cnt.size() < 4) continue;
        //查找最小外接矩形
        cv::RotatedRect rect = cv::minAreaRect(cnt);
        //形态检测isValidBar
        if(!isValidBar(rect)) continue;
        
        bars.push_back(rect);
    }
    return bars;
}

