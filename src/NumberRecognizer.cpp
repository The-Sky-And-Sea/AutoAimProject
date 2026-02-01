#include"NumberRecognizer.h"

NumberRecognizer::NumberRecognizer(const std::string& modelPath){
    //加载模型
    net = cv::dnn::readNetFromONNX(modelPath);
    if(net.empty()){
        std::cout << "failed to load armor_mlp.onnx" << std::endl;
    }
}

//识别数字
std::string NumberRecognizer::recognize(const cv::Mat& roi){
    //空，返回空字符串
    if(roi.empty() || net.empty()){
        return "";
    }
    //转灰度图像
    cv::Mat gray;
    if(roi.channels() == 3){
        cv::cvtColor(roi, gray, cv::COLOR_BGR2GRAY);
    }else{
        gray = roi.clone();
    }

    //调整尺寸为28 * 28
    cv::Mat resized;
    cv::resize(gray, resized, cv::Size(28, 28));

    //归一化到0和1之间并展开为1 * 784
    resized.convertTo(resized, CV_32F, 1.0 / 255.0);
    //1通道
    cv::Mat inputBlob = resized.reshape(1, 1);

    //推理
    net.setInput(inputBlob);
    cv::Mat prob = net.forward().clone(); //shape [1, 10]

    //找最大概率类别
    cv::Point classId;
    double confidence;
    cv::minMaxLoc(prob, nullptr, &confidence, nullptr, &classId);
    
    //只接受数字1，2，3，4，7
    std::vector<int> validIds = {1, 2, 3, 4, 7};
    std::vector<std::string> validlabels = {"1", "2", "3", "4", "7"};

    for(int i = 0; i < validIds.size(); ++i){
        if(classId.x == validIds[i]){
            return validlabels[i];
        }
    }
    //无可靠匹配
    return "";
    //记得加入透视变换

}