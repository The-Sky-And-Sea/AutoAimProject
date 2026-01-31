#include"ArmorMatcher.h"
#include<cmath>

bool ArmorMatcher::isPair(const cv::RotatedRect& left, const cv::RotatedRect& right, 
                const cv::Mat& frame, cv::Mat& outroi, bool& islarge){
    cv::Point2f cL = left.center;
    cv::Point2f cR = right.center;
    if (cL.x >= cR.x) return false;

    float hL = std::max(left.size.width, left.size.height);
    float hR = std::max(right.size.width, right.size.height);
    float avgH = (hL + hR) * 0.5f;
    float dist = sqrt((cR.x - cL.x) * (cR.x - cL.x) + (cR.y - cL.y) * (cR.y - cL.y));

    if (calcAngleDiff(left.angle, right.angle) > 10) return false;
    if (dist < 2.2f * avgH || dist > 4.2f * avgH) return false;
    if (dist > 3.8f * avgH) islarge = true;

    // 构造四角点（简化版：假设灯条竖直）
    cv::Point2f dir = cR - cL;
    float d = cv::norm(dir);
    if (d < 1e-5) return false;
    cv::Point2f u = dir / d;
    cv::Point2f v(-u.y, u.x); // 垂直向上

    cv::Point2f lt = cL + v * (hL * 0.5f);
    cv::Point2f lb = cL - v * (hL * 0.5f);
    cv::Point2f rt = cR + v * (hR * 0.5f);
    cv::Point2f rb = cR - v * (hR * 0.5f);

    std::vector<cv::Point2f> src = {lt, rt, rb, lb};
    float w = d * 0.9f;
    float h = avgH * 1.1f;
    std::vector<cv::Point2f> dst = {{0,0}, {w,0}, {w,h}, {0,h}};

    cv::Mat H = cv::getPerspectiveTransform(src, dst);
    cv::warpPerspective(frame, outroi, H, cv::Size((int)w, (int)h));

    return !outroi.empty();
}


std::vector<Armor> ArmorMatcher::match(const cv::Mat& frame, const std::vector<cv::RotatedRect>& bars){
    //存储已匹配的装甲板
    std::vector<Armor> armors;
    for(int i = 0; i < bars.size(); i++){
        for(int j = 0; j < bars.size(); j++){
            //相同灯条跳过
            if (i == j ) continue;
            cv::Mat roi;
            bool isLarge;
            //如果配对，组建装甲板添加到armors
            if(isPair(bars[i], bars[j], frame, roi, isLarge)){
                Armor armor;
                armor.leftBar = bars[i];
                armor.rightBar = bars[j];
                armor.roi = roi;
                armor.center = (bars[i].center + bars[j].center)* 0.5f;
                armor.islarge = isLarge;
                armors.emplace_back(armor);
            }
        }
    }
    return armors;
}

float ArmorMatcher::calcAngleDiff(float a1, float a2){
    float diff = std::abs(a1 - a2);
    //角度差
    return std::min(diff, 180.0f - diff);
}