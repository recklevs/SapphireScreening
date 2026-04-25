#include "Screener.h"

#include <fstream>
#include <iostream>

/*
Step 5 的职责：
1. 把 Step 4 提取出的特征（mean_dh_nm, stddev_dh_nm）转成评分
2. 把评分结果和关键特征写入 result.csv
3. 把 delta_H 输出为伪彩色热力图，方便观察材料去除分布
*/


SampleResult Screener::computeScore(const std::string& sample_id,
    const FeatureResult& feat)
{
    SampleResult result = { sample_id, 0.0, 0.0, 0.0 };

    // Step 4 无效时，不继续评分
    if (!feat.valid) {
        std::cerr << "[Screener] FeatureResult 无效，无法计算评分" << std::endl;
        return result;
    }

    // 效率分：mean_dh_nm 距目标值 TARGET_DH_NM 越近越高
   // 相对偏差超过目标值本身（rate_err >= 1）时归零
    double depth_err = std::abs(feat.mean_dh_nm - target_dh_nm) / target_dh_nm;//相对偏差 = |实际 - 目标| / 目标
    double s_depth = std::max(0.0, 1.0 - depth_err);
    // 均匀性分：标准差越小越好，超过 sigma_MAX_NM 上限时归零
    double s_uni = std::max(0.0,1.0 - feat.stddev_dh_nm / sigma_max_nm);

    // 综合评分：按既定权重合成为 [0,100]
    double score = 100.0 * (w1 * s_depth + w2 * s_uni);

    result.s_depth = s_depth;
    result.s_uni = s_uni;
    result.score = score;

    std::cout << "[Screener] sample_id=" << result.sample_id
        << "  s_depth=" << result.s_depth
        << "  s_uni=" << result.s_uni
        << "  score=" << result.score << std::endl;

    return result;
}

bool Screener::saveResultCSV(const SampleResult& r, const FeatureResult& feat,
    const std::string& csv_path)
{
    // 若文件不存在，先写表头；若已存在，则在末尾追加
    std::ifstream fin(csv_path);
    const bool file_exists = fin.good();//fin.good() 检查流是否处于有效状态。如果文件存在且可读返回 true，
    fin.close();

    std::ofstream file(csv_path, std::ios::app); //创建输出文件流 file，以 追加模式（std::ios::app）打开 csv_path
    if (!file.is_open()) {
        std::cerr << "[Screener] 无法写入 CSV 文件: " << csv_path << std::endl;
        return false;
    }

    if (!file_exists) {
        file << "sample_id,mean_dh_nm,stddev_dh_nm,s_mrr,s_uni,score\n";
    }

    file << r.sample_id << ","
        << feat.mean_dh_nm << ","
        << feat.stddev_dh_nm << ","
        << r.s_depth << ","
        << r.s_uni << ","
        << r.score << "\n";

    file.close();

    std::cout << "[Screener] 结果已写入 CSV: " << csv_path << std::endl;
    return true;
}
/*
第一次运行（result.csv 不存在）,fin.good()=false,!file_exists=true,
ofstream，以 app 模式创建新文件，先写表头及数据。
第二次以后运行（result.csv 已存在）， fin.good() = true，!file_exists=false，
ofstream 以 app 模式打开已有文件，直接追加数据。
std::ios::app使每次写入都会自动定位到文件的末尾，保证数据累积。
*/

bool Screener::saveHeatmap(const cv::Mat& delta_H,
    const std::string& image_path)
{
    if (delta_H.empty()) {
        std::cerr << "[Screener] delta_H 为空，无法生成热力图" << std::endl;
        return false;
    }

    double min_val = 0.0;
    double max_val = 0.0;
    cv::minMaxLoc(delta_H, &min_val, &max_val);

    // 全图数值完全相同时无法有效归一化
    if (max_val - min_val < 1e-12) {
        std::cerr << "[Screener] delta_H 范围过小，无法生成热力图" << std::endl;
        return false;
    }

    cv::Mat normalized;
    cv::Mat delta_8u;
    cv::Mat heatmap;

    // 线性映射到 [0,255]
    cv::normalize(delta_H, normalized, 0, 255, cv::NORM_MINMAX);
    normalized.convertTo(delta_8u, CV_8U);

    // 使用 JET 生成伪彩色图
    cv::applyColorMap(delta_8u, heatmap, cv::COLORMAP_JET);

    if (!cv::imwrite(image_path, heatmap)) {
        std::cerr << "[Screener] 热力图保存失败: " << image_path << std::endl;
        return false;
    }

    std::cout << "[Screener] 热力图已保存: " << image_path << std::endl;
    return true;
}
