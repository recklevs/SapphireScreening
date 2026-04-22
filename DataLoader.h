#pragma once
#include <opencv2/opencv.hpp>
#include <string>

class DataLoader {
public:
    // 解析 CSV/DAT 文件，将高精度浮点相位值（单位：弧度）读入 CV_32F 类型的矩阵。
    static cv::Mat loadPhaseCSV(const std::string& filepath,
        int skip_rows = 0);//skip_rows：跳过的表头行数

    // // 验证抛光前后测量的两个矩阵尺寸是否一致（频域配准前必须调用）
    static bool validatePair(const cv::Mat& before,
        const cv::Mat& after);
};
