#include"NumberRecognizer.h"

NumberRecognizer::NumberRecognizer(const std::string& templateDir){
    std::vector<int> validNumbers = {1, 2, 3, 4, 7};
    //加载数字模板图片
    for(int num : validNumbers){
        std::string fileName = "../" + templateDir + "/" + std::to_string(num) + ".png";
        cv::Mat tmpl = cv::imread(fileName, cv::IMREAD_GRAYSCALE);
        //防止img这个文件夹中无图片
        if(tmpl.empty()){
            std::cout << "Failed to load template: "<< 
                fileName << std::endl;
            continue;
        }
        //将成功加载的图片存到templates中
        templates.emplace_back(tmpl);
        labels.emplace_back(std::to_string(num));
    }
    //templates为空则在控制台提醒
    if(templates.empty()){
        std::cout << "No templates loaded from" << templateDir << std::endl;
    }
}

cv::Mat NumberRecognizer::preprocessROI(const cv::Mat& roi){
    //图片为空直接返回
    if(roi.empty()) return roi;
    //灰度图像
    cv::Mat gray;
    //三通道彩色图转灰度图
    if(roi.channels() == 3){
        cv::cvtColor(roi, gray, cv::COLOR_BGR2GRAY);
    }else{
        //避免后续操作意外修改图片roi，复制一份给gray
        gray = roi.clone();
    }
    //二值化
    cv::Mat binary;
    cv::threshold(gray, binary, 0 , 255, cv::THRESH_BINARY | cv::THRESH_OTSU);

    return binary;
}

std::string NumberRecognizer::recognize(const cv::Mat& roi){
    //空，返回空字符串
    if(templates.empty() || roi.empty()){
        return "";
    }
    //处理图像
    cv::Mat processedROI = preprocessROI(roi);
    double bestScore = -1.0;
    int bestIndex = -1;

    for(int i = 0; i < templates.size(); ++i){
        //取出模板图片
        const cv::Mat& tmpl = templates[i];

        //确保ROI >= 模板
        if(processedROI.rows < tmpl.rows || processedROI.cols < tmpl.cols) continue;
        cv::Mat result;
        //模板匹配
        cv::matchTemplate(processedROI, tmpl, result, cv::TM_CCOEFF_NORMED);
        double minVal, maxVal;
        cv::minMaxLoc(result, &minVal, &maxVal);//找最大匹配分数
        
        if(maxVal > bestScore){
            bestScore = maxVal;
            bestIndex = static_cast<int>(i);
        }
    }

    if(bestScore >= 0.3 && bestIndex >= 0){
        return labels[bestIndex];
    }
    //无可靠匹配
    return "";
    //记得加入透视变换

}