#include "FeatureExtractor.h"
#include <iostream>
#include <cmath>


FeatureResult FeatureExtractor::compute(const cv::Mat& delta_H,
    cv::Point2d shift)
{
    FeatureResult result = { 0, 0, false };//聚合初始化

    if (delta_H.empty()|| delta_H.channels() != 1) {
        std::cerr << "[FeatureExtractor] delta_H 为空或者不是单通道浮点矩阵" << std::endl;
        return result;
    }

    // 根据 shift 计算有效 ROI，裁掉 warpAffine 补零的边缘
    int left = (int)std::ceil(std::max(0.0, shift.x));//ceil向上取整
    int right = (int)std::ceil(std::max(0.0, -shift.x));
    int top = (int)std::ceil(std::max(0.0, shift.y));
    int bottom = (int)std::ceil(std::max(0.0, -shift.y));

    int roi_x = left;
    int roi_y = top;
    int roi_w = delta_H.cols - left - right;
    int roi_h = delta_H.rows - top - bottom;

    if (roi_w <= 0 || roi_h <= 0) {
        std::cerr << "[FeatureExtractor] ROI 无效，平移量过大" << std::endl;
        return result;
    }

    cv::Mat roi = delta_H(cv::Rect(roi_x, roi_y, roi_w, roi_h));

    // 在 ROI 内计算均值和标准差
    cv::Scalar mean_val, std_val;
    cv::meanStdDev(roi, mean_val, std_val);

    result.mean_dh_nm = mean_val[0];
    result.stddev_dh_nm = std_val[0];
    result.valid = true;

    std::cout << "[FeatureExtractor] ROI=" << roi_w << "x" << roi_h
        << "  mean=" << result.mean_dh_nm
        << "  std=" << result.stddev_dh_nm << " nm" << std::endl;

    return result;

}