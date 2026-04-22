#pragma once
#include <opencv2/opencv.hpp>

class PhaseDiff {
public:
    // 计算 ΔH 矩阵（单位：nm）
    // phi_before / phi_after：抛光前后蓝宝石晶棒表面的干涉相位矩阵(phi_after经step2配准)，CV_32F，单位 rad
    static cv::Mat compute(const cv::Mat& phi_before,
                          const cv::Mat& phi_after,
                          double lambda_nm ,
                          double n );
};