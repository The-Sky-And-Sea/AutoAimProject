#include"ArmorMatcher.h"

bool ArmorMatcher::isPair(const cv::RotatedRect& left, 
            const cv::RotatedRect& right, cv::Rect& outroi, bool islarge){
    cv::Point2f centerL = left.center;
    cv::Point2f centerR = right.center;
    
    //左侧灯条必须在左侧，避免重复检测
    if(centerL.x >= centerR.x) return false;

    //获取左侧灯条矩形的高度
    float heightL = left.size.width > left.size.height? left.size.width:left.size.height;
    //获取右侧灯条矩形的高度
    float heightR = right.size.width > right.size.height? right.size.width:right.size.height;

    //获取灯条矩形的平均高度
    float avgHeight = (heightL + heightR) * 0.5f;
    //获取两灯条之间的距离
    float dist = cv::norm(centerL.x - centerR.x);

    //几何约束
    //两个灯条间的角度差不能多大
    if(calcAngleDiff(left.angle, right.angle) > 10) return false;
    //灯条间的水平距离不能离谱
    if(dist < 2.2f * avgHeight || dist > avgHeight * 4.2) return false;
    //提升鲁棒性
    if(dist > avgHeight * 3.6 && dist < avgHeight * 4.2) islarge = true;

    //ROI（数字区域
    //   - 宽度：灯条内侧间距（近似 distX），可微调
    //   - 高度：灯条高度 × 2.2（≈125mm / 57mm）
    float roiWidth = dist * 0.9f;  // 略小于中心距，避免包含灯条本体
    float roiHeight = avgHeight * 2.2f;

    // 4. 垂直定位：数字贴纸居中，灯条在底部 → ROI 上移
    float bottomY = std::min(centerL.y - heightL * 2.05f, centerR.y - heightR * 2.05f);
    float roiCenterY = bottomY + roiHeight * 0.5f;
    
    //构造ROI
    cv::Point2f roiTopLeft(
        centerL.x + (dist - roiWidth) * 0.5f,
        roiCenterY + 0.5f * roiHeight 
    );
    //ROI区域矩形
    outroi = cv::Rect(
        static_cast<int>(roiTopLeft.x),
        static_cast<int>(roiTopLeft.y),
        static_cast<int>(roiWidth),
        static_cast<int>(roiHeight)
    );
    //防止x和y越界
    if(outroi.x < 0) outroi.x = 0;
    if(outroi.y < 0) outroi.y = 0;
    
    return true;
}


std::vector<Armor> ArmorMatcher::match(const std::vector<cv::RotatedRect>& bars){
    //存储已匹配的装甲板
    std::vector<Armor> armors;
    for(int i = 0; i < bars.size(); i++){
        for(int j = 0; j < bars.size(); j++){
            //相同灯条跳过
            if (i == j ) continue;
            cv::Rect roi;
            bool isLarge;
            //如果配对，组建装甲板添加到armors
            if(isPair(bars[i], bars[j], roi, isLarge)){
                Armor armor;
                armor.leftBar = bars[i];
                armor.rightBar = bars[j];
                armor.roi = roi;
                armor.center = (bars[i].center + bars[j].center)* 0.5f;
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