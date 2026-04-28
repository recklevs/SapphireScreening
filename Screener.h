#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include "FeatureExtractor.h"
#include "Config.h"

struct SampleResult {
    std::string sample_id;
    double s_depth;       // 平均去除深度相对目标值的匹配分 [0,1]
    double s_uni;       // 均匀性分 [0,1]
    double score;       // 加权总分 [0,100]
};

class Screener {
public:
    static SampleResult computeScore(const std::string& sample_id,
        const FeatureResult& feat);

    static bool saveResultCSV(const SampleResult& r, const FeatureResult& feat,
        const std::string& csv_path);

    static bool saveHeatmap(const cv::Mat& delta_H,
        const std::string& image_path);

    static void sortCSVByScore(const std::string& input_csv,
        const std::string& output_csv);
};
