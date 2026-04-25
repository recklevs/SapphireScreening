#pragma once
#include<opencv2/opencv.hpp>
struct FeatureResult {
    double mean_dh_nm;    // ROI 内 ΔH 均值（nm）平均去除深度
    double stddev_dh_nm;  // ROI 内 ΔH 标准差（nm）表面均匀性
    bool   valid;         // ROI 太小时为 false
};

class FeatureExtractor {
public:
    static FeatureResult compute(const cv::Mat& delta_H,
        cv::Point2d shift);
};