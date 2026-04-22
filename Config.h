#pragma once

// ── 光学物理常量 ──────────────────────────────
// 修改这里来适配不同实验批次

constexpr double lambda_nm = 632.8;   // 光源波长 (nm)，HeNe激光默认值
constexpr double n = 1.0;     // 折射率 n，空气介质=1.0,非蓝宝石介质折射率
// 若浸液测量改为对应液体折射率

// ── 筛选评分参数 ──────────────────────────────
constexpr double TARGET_DH_NM = 50.0;  // 目标蚀刻深度 (nm)
constexpr double SIGMA_MAX_NM = 20.0;  // σ 归一化上限 (nm)
constexpr double W1_RATE = 0.4;   // 速率权重
constexpr double W2_UNIFORM = 0.6;   // 均匀性权重

// ── MRR 合理区间（最小可接受指标）────────────
constexpr double MRR_MIN_NM = 5.0;   // ΔH 均值下限，低于此视为无效样本
constexpr double MRR_MAX_NM = 200.0; // ΔH 均值上限，超出视为异常
