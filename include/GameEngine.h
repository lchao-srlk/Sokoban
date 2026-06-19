#pragma once
#include "Map.h"
#include "Player.h"
#include "LevelManager.h"

class GameEngine {
public:
    GameEngine();
    void run();   // 主循环入口，会一直运行直到游戏退出

private:
    // 核心组件
    Map map;
    Player player;
    LevelManager levelManager;

    // 游戏状态变量
    int currentLevel = 0;      // 当前关卡索引（从0开始）
    bool levelCompleted = false;
    bool isRunning = true;

    // 内部方法
    void processInput();         // 处理键盘输入（移动、重置、下一关、退出）
    void update();               // 更新游戏逻辑（例如胜利检测）
    void render();               // 绘制所有图形

    bool checkVictory();         // 检查当前地图是否所有目标点都有箱子
    void loadCurrentLevel();     // 加载 currentLevel 对应的关卡
    void goToNextLevel();        // 进入下一关（如果存在）
};