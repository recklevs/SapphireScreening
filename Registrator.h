#pragma once
#include <opencv2/opencv.hpp>

class Registrator {
public:
    // 估计 after 相对 before 的平移偏移量（单位：像素）
    static cv::Point2d estimateShift(const cv::Mat& before,
        const cv::Mat& after);

    // 根据偏移量对 after 做平移校正，返回对齐后的矩阵
    static cv::Mat align(const cv::Mat& after,
        cv::Point2d shift);
};