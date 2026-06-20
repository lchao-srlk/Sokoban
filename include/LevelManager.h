#pragma once
#include <string>
#include "Map.h"
#include "Player.h"

class LevelManager {
public:
    LevelManager() = default;

    // 设置关卡文件路径（默认 "levels.txt"）
    // void setFilePath(const std::string& path) { filePath_ = path; }

    // 从文件加载指定编号的关卡。
    // 成功：用数据填充 map 和 player，返回 true。
    // 失败（文件不存在、格式错误、没有该关卡）：返回 false，map 和 player 保持不变。
    bool loadLevel(int levelIndex, Map& map, Player& player);

private:
    // std::string filePath_ = "../levels.txt";
};