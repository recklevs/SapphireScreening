#include "Screener.h"
#include <algorithm>
#include <fstream>
#include <iostream>

/*
Step 5 的职责：
1. 把 Step 4 提取出的特征（mean_dh_nm, stddev_dh_nm）转成评分
2. 把评分结果和关键特征写入 result.csv
3. 把 delta_H 输出为伪彩色热力图，方便观察材料去除分布
4. 把result.csv的score数据按高到低排列并注明ID和配比，写入sort.csv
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
   // 相对偏差超过目标值本身（depth_err >= 1）时归零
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

    /*
   固定色标范围的核心思想：
   不再按每张图自己的 min/max 拉伸，
   而是统一按 [heatmap_min_nm, heatmap_max_nm] 做映射。
   这样不同样件之间的颜色才具有可比性。
   */

    cv::Mat clipped = delta_H.clone();

    // 大于上限的值截断:大于 heatmap_max_nm 的元素被赋值为 heatmap_max_nm
    cv::threshold(clipped, clipped, heatmap_max_nm, heatmap_max_nm, cv::THRESH_TRUNC);

    // 小于下限的值截断到 heatmap_min_nm
    cv::Mat below_mask = (clipped < heatmap_min_nm);// clipped 中小于 heatmap_min_nm 的像素位置，掩码值为 255（真）；其余位置为 0（假）。
    /*OpenCV 重载了运算符 <，使其能够接受一个 cv::Mat 和一个标量（heatmap_min_nm）。运算会遍历矩阵的每一个元素，将每个元素与标量进行比较，生成一个与源矩阵尺寸完全相同的 cv::Mat 作为结果。*/
    clipped.setTo(heatmap_min_nm, below_mask);//将 clipped 中由 below_mask 指定为 true 的像素位置，设置为 heatmap_min_nm。

    // 将clipped 的像素值从区间 [heatmap_min_nm, heatmap_max_nm]线性映射到 图像灰度范围[0,255]
    cv::Mat normalized = (clipped - heatmap_min_nm) *
        (255.0 / (heatmap_max_nm - heatmap_min_nm));

    cv::Mat delta_8u;
    cv::Mat heatmap;
    normalized.convertTo(delta_8u, CV_8U);

    // 使用 JET 伪彩色图
    cv::applyColorMap(delta_8u, heatmap, cv::COLORMAP_JET);

    if (!cv::imwrite(image_path, heatmap)) {
        std::cerr << "[Screener] 热力图保存失败: " << image_path << std::endl;
        return false;
    }

    std::cout << "[Screener] 热力图已保存: " << image_path
        << "  (fixed range: " << heatmap_min_nm
        << " ~ " << heatmap_max_nm << " nm)" << std::endl;

    return true;
}
/*
打开输入文件
跳过表头
定义局部 struct Row
逐行解析并装入 std::vector<Row>
std::sort
打开输出文件
写表头
写排序结果
输出完成日志
*/

 void Screener::sortCSVByScore(const std::string& input_csv,
    const std::string& output_csv)
{
    // 读取 result.csv
    std::ifstream file(input_csv);
    if (!file.is_open()) {
        std::cerr << "[Screener] 无法读取: " << input_csv << std::endl;
        return;
    }
    std::string header,line;
    if (!std::getline(file, header))//getline从第0个字符读到\n，塞入表头header
    {
        std::cerr << "[Screener]csv未读到表头，文件为空或格式错误：" << input_csv << std::endl;
        file.close();
        return;
    }
    struct Row {
        std::string sample_id;
        double score;
        std::string formula_note;
    };
    std::vector<Row> records;//创建容器来存放结构体记录
    while (std::getline(file, line))
    {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string ceil;
        std::vector<std::string>  columns;    //暂存一行数据
        while(std::getline(ss,ceil,','))//使用逗号拆分当前行
        { 
            columns.push_back(ceil);
        }
        if (columns.size() < 6) continue;//校验result.csv 至少应有 6 列:sample_id,mean,std,s_depth,s_uni,score
        Row r;
        r.sample_id = columns[0];
        try { r.score = std::stod(columns[5]); }//解析字符串到数字较高危,需要异常处理
        catch (...) { continue; }

        // 查 composition_map，执行查表动作，将配方补全，找不到标记 unknown
        auto it = composition_map.find(r.sample_id);
        if (it != composition_map.end())
            r.formula_note = it->second;// 查到了，写入具体的配方描述
        else
            r.formula_note = "unknown";

        records.push_back(r);
    }
    file.close();
    // 降序排列：分数高的排在前面
    std::sort(records.begin(), records.end(), [](const Row& a, const Row& b) 
    {return a.score > b.score;});
    std::cout << "[Screener] 排序完成，共处理 " << records.size() << " 条有效样件记录。" << std::endl;
        
    std::ofstream fout(output_csv);//覆盖重写:每次运行都会清空旧的 sort.csv重新写一份最新排序结果
        if (!fout.is_open()) {
            std::cerr << "[Screener] 无法写入: " << output_csv << std::endl;
            return;
        }
        fout << "Score,Sample_ID,Formula_Composition_Note\n";//写入表头
        for (const auto& r : records)
        {
            fout << r.score << ","
                << r.sample_id<< ","
                << r.formula_note << "\n"; 
        }
        fout.close();
        std::cout << "[Screener] 筛选排行已更新！ " << std::endl;
        std::cout << " - 输入源: " << input_csv << std::endl;
        std::cout << " - 输出目标: " << output_csv << std::endl;
}
