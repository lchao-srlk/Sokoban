#pragma once
#include "GameTypes.h"
#include <vector>

class Map
{
public:
    Map() = default;

    // 重置地图大小，恢复默认状态
    void resize(int width, int height);

    // 设置地图单元种类，在加载地图时使用
    void setGround(int x, int y, GroundType type);

    // 设置物体种类，在物体移动时使用
    void setObject(int x, int y, ObjectType type);

    // 查询接口
    GroundType getGround(int x, int y) const;
    ObjectType getObject(int x, int y) const;

    bool isWall(int x, int y) const;
    bool isGoal(int x, int y) const;

    int getWidth() const;
    int getHeight() const;

    void drawCell(int x, int y) const;
    void drawMap() const;

private:
    int width = 0;
    int height = 0;
    std::vector<std::vector<GroundType>> ground;
    std::vector<std::vector<ObjectType>> object;
};