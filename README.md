# SapphireScreening

基于 C++ 和 OpenCV 的蓝宝石样品筛选实验工具。程序读取处理前后的相位 CSV，进行图像配准和相位差分，提取特征后为样品评分，并导出按得分排序的 CSV。

使用 Visual Studio 打开 `SapphireScreening.sln`，配置 OpenCV 后，在 `Config.h` 中填写输入、输出路径和样品参数，再构建并运行。
