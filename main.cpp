#include <iostream>

#include "Config.h"
#include "DataLoader.h"
#include "PhaseDiff.h"
#include "Screener.h"
#include "Registrator.h"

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
    cv::Mat before = DataLoader::loadPhaseCSV("C:\\Users\\a1886\\Desktop\\testcsv\\B_before_v2.csv", 1); // 跳1行表头
    cv::Mat after = DataLoader::loadPhaseCSV("C:\\Users\\a1886\\Desktop\\testcsv\\B_after_v2.csv", 1);

    if (!DataLoader::validatePair(before, after)) {
        return -1;
    }

    // --- Step 2: 亚像素配准 (Registrator) ---
    cv::Point2d shift = Registrator::estimateShift(before, after);
    cv::Mat after_aligned = Registrator::align(after, shift);

    // --- Step 3: 相位差分 (PhaseDiff) ---
    cv::Mat delta_H = PhaseDiff::compute(before, after_aligned, lambda_nm, n);
























}