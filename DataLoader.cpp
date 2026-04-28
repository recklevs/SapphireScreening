#include "DataLoader.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

/*打开文件
↓
跳过 skip_rows 行表头
↓
逐行解析 CSV → 填充 vector<vector<float>> rows
↓
校验矩形结构 → 分配 cv::Mat → 拷贝数据 → 返回 Mat */

cv::Mat DataLoader::loadPhaseCSV(const std::string& filepath, int skip_rows)
{
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "[DataLoader] 无法打开文件: " << filepath << std::endl;
        return  cv::Mat();
    }

    std::vector<std::vector<float>> rows; 
    /*创建一个二维动态数组，用来临时保存从 CSV 文件中读到的所有数值。
    外层 vector：对应 CSV 文件的“行”。每解析完一行并 push_back，它就多一行。
    内层 vector：对应 CSV 文件的“列”。每行里有多少个逗号分隔的数字，它就有多长。*/
    
    std::string line;//临时存放文件中的每一行文本。
    int current_row = 0;//计数器，记录当前已经读过的行数

    while (std::getline(file, line)) {
        if (current_row++ < skip_rows) continue;//跳过前 N 行表头
        std::stringstream ss(line);//创建一个字符串流对象 ss，并用当前读取的行字符串 line 初始化。
        std::string cell;//用于临时存储每次从 stringstream 中读取的一个单元格（即两个逗号之间的内容)
        std::vector<float> row_data;//暂存当前一行解析出来的所有浮点数

        while (std::getline(ss, cell, ','))//在ss中循环输出参数cell,以逗号作为分隔符
        {
            if (cell.empty()) {
                std::cerr << "[DataLoader] 第 " << current_row
                    << " 行存在空单元格，文件可能损坏，终止加载" << std::endl;
                return cv::Mat();
            }//空单元格检查
            try {
                row_data.push_back(std::stof(cell));//将string to float后的数据添加到当前行的 vector<float> 中
            }
            catch (const std::exception&) {
                std::cerr << "[DataLoader] 第 " << current_row
                    << " 行含非数字内容: \"" << cell
                    << "\"，文件可能损坏，终止加载" << std::endl;
                return cv::Mat();
            }
        }
            /*std::stof 会主动抛 std::invalid_argument 或 std::out_of_range异常，两者都是 std::exception 的子类*/
        if (!row_data.empty())
            rows.push_back(row_data);//将当前解析好的单行浮点数数组（row_data）添加到二维数组 rows 中
    }
    if (rows.empty()) {
        std::cerr << "[DataLoader] 文件解析结果为空: " << filepath << std::endl;
        return cv::Mat();
    }
    //把二维 vector 转换成 OpenCV 的 cv::Mat 矩阵并返回。
    int n_rows = static_cast<int>(rows.size());//每解析 CSV 的一行数据，就会 push_back 一个 vector<float> 到 rows 中。因此 rows.size() 直接等于矩阵的行数。
    int n_cols = static_cast<int>(rows[0].size());//返回第一行中浮点数的个数，即 CSV 文件的列数。
    cv::Mat mat(n_rows, n_cols, CV_32F);//创建 OpenCV 矩阵（单通道 32 位浮点型）

    for (int i = 0; i < n_rows; ++i) {
        // 关键校验：检查当前行的列数是否与第一行一致
        if (rows[i].size() != static_cast<size_t>(n_cols)) {
            std::cerr << "[DataLoader] 严重错误: 第 " << i << " 行数据长度不匹配 (期望 "
                << n_cols << "，实际 " << rows[i].size() << ")。" << std::endl;
            std::cerr << "[DataLoader] 文件可能损坏，加载中止。" << std::endl;
            return cv::Mat(); // 熔断机制：返回空矩阵，由 main 函数拦截报错
        }
        // 校验通过，执行拷贝
        for (int j = 0; j < n_cols; ++j) {
            mat.at<float>(i, j) = rows[i][j];
        }
    }
    /*
    // 逐行 memcpy方法
for (int i = 0; i < n_rows; ++i) {
    // 关键：确保当前行的数据量确实等于矩阵列数，防止内存越界
    if (rows[i].size() != static_cast<size_t>(n_cols)) {
        throw std::runtime_error("CSV column mismatch at row " + std::to_string(i));
    }

    std::memcpy(mat.ptr<float>(i), rows[i].data(), n_cols * sizeof(float));
}
    */
    std::cout << "[DataLoader] 加载成功: " << filepath
        << "  尺寸: " << n_rows << " x " << n_cols << std::endl;
    return mat;
    }

bool DataLoader::validatePair(const cv::Mat& before, const cv::Mat& after)
{
    if (before.empty() || after.empty()) {
        std::cerr << "[DataLoader] 验证失败：矩阵为空" << std::endl;
        return false;
    }
    if (before.size() != after.size()) {
        std::cerr << "[DataLoader] 验证失败：尺寸不一致  "
            << "before=" << before.rows << "x" << before.cols
            << "  after=" << after.rows << "x" << after.cols
            << std::endl;
        return false;
    }
    return true;
}








   