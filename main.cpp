#include <iostream>

#include "Config.h"
#include "DataLoader.h"
#include "Registrator.h"
#include "PhaseDiff.h"
#include "FeatureExtractor.h"
#include "Screener.h"

/*SapphireScreening/项目架构
├── SapphireScreening.sln
├── src/
│   ├── config.h           ← 存放物理常量、权重、阈值
│   ├── main.cpp           ← 程序入口
│   ├── DataLoader.h/.cpp  ← Step 1：数据读取
│   ├── Registrator.h/.cpp ← Step 2：图像配准
│   ├── PhaseDiff.h/.cpp   ← Step 3：相位差分
│   ├── FeatureExtractor.h/.cpp ← Step 4：特征提取
│   └── Screener.h/.cpp    ← Step 5：筛选决策（
└── data/
    ├── sample_before.csv
    └── sample_after.csv*/


int main()
{
    // --- Step 1: 数据加载 ---
    cv::Mat before = DataLoader::loadPhaseCSV("C:\\Users\\a1886\\Desktop\\testcsv\\C_before_v2.csv", 1); // 跳1行表头
    cv::Mat after = DataLoader::loadPhaseCSV("C:\\Users\\a1886\\Desktop\\testcsv\\C_after_v2.csv", 1);

    if (!DataLoader::validatePair(before, after)) {
        return -1;
    }

    // --- Step 2: 亚像素配准 (Registrator) ---
    cv::Point2d shift = Registrator::estimateShift(before, after);
    cv::Mat after_aligned = Registrator::align(after, shift);

    // --- Step 3: 相位差分 (PhaseDiff) ---
    cv::Mat delta_H = PhaseDiff::compute(before, after_aligned, lambda_nm, n);

    // --- Step 4: 特征提取 (FeatureExtractor) ---
    FeatureResult feat = FeatureExtractor::compute(delta_H, shift);

    if (!feat.valid)
        return -1;

    // --- Step 5: 系统评分 (Screener) ---
    SampleResult result = Screener::computeScore("A1", feat);
    Screener::saveResultCSV(result, feat, "C:\\Users\\a1886\\Desktop\\testcsv\\result.csv");
    Screener::saveHeatmap(delta_H, "C:\\Users\\a1886\\Desktop\\testcsv\\A1_heatmap.png");

    return 0;
}

















