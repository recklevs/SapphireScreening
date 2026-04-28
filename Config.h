#pragma once
#include <map>
#include <string>
// ── 光学物理常量 ──────────────────────────────
constexpr double lambda_nm = 632.8;   // 光源波长 (nm)，HeNe激光默认值
constexpr double n = 1.0;     // 折射率 n，空气介质=1.0,非蓝宝石介质折射率
// 若浸液测量改为对应液体折射率

// ── 筛选评分参数 ──────────────────────────────
constexpr double target_dh_nm = 50.0;  // 目标蚀刻深度 (nm)
constexpr double sigma_max_nm = 20.0;  // 允许的最大标准差阈值 (nm)
constexpr double w1 = 0.4;   // 速率权重
constexpr double w2 = 0.6;   // 均匀性权重
constexpr double heatmap_min_nm = 0;  // 热力图统一下限 (nm)
constexpr double heatmap_max_nm = 50.0;   // 热力图统一上限 (nm)

// ── 路径参数化 ──────────────────────────────
const std::string before_csv = "C:\\Users\\a1886\\Desktop\\testcsv\\B_before_v2.csv";
const std::string after_csv = "C:\\Users\\a1886\\Desktop\\testcsv\\B_after_v2.csv";
const std::string result_csv = "C:\\Users\\a1886\\Desktop\\testcsv\\result.csv";
const std::string sample_id = "A1";
const std::string heatmap_path = "C:\\Users\\a1886\\Desktop\\testcsv\\A1_heatmap.png";
const std::string sort_csv = "C:\\Users\\a1886\\Desktop\\testcsv\\sort.csv";

// ──定义配方映射表 ──────────────────────────────
 const std::map<std::string, std::string> composition_map = {
    { "A1", "SiO2S:% | pH Adjuster:% | Additive:% | Water:%" },
    { "A2", "SiO2S:% | pH Adjuster:% | Additive:% | Water:%" },
    { "A3", "SiO2S:% | pH Adjuster:% | Additive:% | Water:%" },
    { "A4", "SiO2S:% | pH Adjuster:% | Additive:% | Water:%" },
    { "A5", "SiO2S:% | pH Adjuster:% | Additive:% | Water:%" }
};