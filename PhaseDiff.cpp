#include "PhaseDiff.h"
#include <iostream>

cv::Mat PhaseDiff::compute(const cv::Mat& phi_before,
    const cv::Mat& phi_after,
    double lambda_nm,
    double n)
{
    // Step 1：确保相位矩阵为 32 位浮点格式（CV_32F）
    CV_Assert(phi_before.type() == CV_32FC1);
    CV_Assert(phi_after.type() == CV_32FC1);
    if (phi_before.size() != phi_after.size()) {
        std::cerr << "[PhaseDiff] 错误: 两个相位矩阵尺寸不一致" << std::endl;
        return cv::Mat();
    }
    // Step 2：逐像素相减得到 ΔΦ（单位：rad）
    //ΔΦ = Φ_after - Φ_before
    cv::Mat delta_phi = phi_after - phi_before;

    // Step 3：代入物理公式转换为蚀刻深度
    // ΔH (nm) = ΔΦ × λ / (4π × n)
    double factor = lambda_nm / (4.0 * CV_PI * n);
    cv::Mat delta_H = delta_phi * static_cast<float>(factor);

    // Step 4：打印统计信息，方便调试
    double min_val, max_val;
    cv::minMaxLoc(delta_H, &min_val, &max_val);//cv::minMaxLoc 用于查找矩阵中全局最小值和最大值及其位置
    std::cout << "[PhaseDiff] ΔH 范围: "
        << min_val << " ~ " << max_val << " nm" << std::endl;

    return delta_H;  // 单位 nm,每个像素点的材料去除深度
}