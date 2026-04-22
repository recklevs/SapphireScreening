#include "Registrator.h"
#include <iostream>

cv::Point2d Registrator::estimateShift(const cv::Mat& before,
    const cv::Mat& after)
{
    CV_Assert(before.type() == CV_32F);
    CV_Assert(after.type() == CV_32F);

    // 用相位相关法估计平移偏移，支持亚像素精度
    double response = 0.0;// response（峰值相关强度）
    cv::Point2d shift = cv::phaseCorrelate(before, after, cv::noArray(), &response);
    if (response < 0.1) {
        std::cout << "[警告] 配准强度过低 (" << response << ")，结果可能不可靠！" << std::endl;
    }
    std::cout << "[Registrator] 偏移量: dx="
        << shift.x << "  dy=" << shift.y << " px" << std::endl;

    return shift;
}
/*estimateShift 内部计算并返回一个 cv::Point2d 对象。
这个返回值被复制（或拷贝）到调用者（如 main 函数）中的局部变量 shift 里。
然后，调用 align 时，再将这个局部变量 shift 作为参数传递给 align 函数。
*/
cv::Mat Registrator::align(const cv::Mat& after,
    cv::Point2d shift)
{
    // 反向平移：把 after 移回与 before 对齐的位置
    cv::Mat M = (cv::Mat_<double>(2, 3) << 1.0, 0.0, -shift.x, 0.0, 1.0, -shift.y);
    cv::Mat after_aligned;
    cv::warpAffine(after, after_aligned, M, after.size(),
        cv::INTER_LINEAR,            // 亚像素精度保证
        cv::BORDER_CONSTANT,         // 使用一个固定的常数值填充所有越界像素
        cv::Scalar(0));             //边缘补0，保持数据纯净
    return after_aligned;
}