#include "LevelManager.h"
#include "Map.h"
#include "Player.h"
#include "GameEngine.h"
#include "GameTypes.h"
#include <graphics.h>
#include <fstream>
#include <string>

void Map::drawCell(int x, int y) const
{
    int left = x * CELL_SIZE;
    int top = y * CELL_SIZE;
    int right = left + CELL_SIZE;
    int bottom = top + CELL_SIZE;

    GroundType g = this->getGround(x, y);
    ObjectType o = this->getObject(x, y);

    switch (g)
    {
        case GroundType::WALL:
            setfillcolor(DARKGRAY);
            fillrectangle(left, top, right, bottom);
            break;
        case GroundType::FLOOR:
            setfillcolor(LIGHTGRAY);
            fillrectangle(left, top, right, bottom);
            break;
        case GroundType::GOAL:
            setfillcolor(LIGHTGRAY);
            fillrectangle(left, top, right, bottom);
            setfillcolor(YELLOW);
            fillcircle(left + CELL_SIZE/2, top + CELL_SIZE/2, CELL_SIZE/4);
            break;
    }
    // 绘制物体
    if (o == ObjectType::PLAYER)
    {
        setfillcolor(GREEN);
        fillcircle(left + CELL_SIZE/2, top + CELL_SIZE/2, CELL_SIZE/3);
    }
    else if (o == ObjectType::BOX)
    {
        setfillcolor(BROWN);
        fillrectangle(left + 5, top + 5, right - 5, bottom - 5);
        // 如果箱子在目标点上，加额外标记，画个圆圈
        if (g == GroundType::GOAL)
        {
            setfillcolor(RGB(255, 200, 0));
            fillcircle(left + CELL_SIZE/2, top + CELL_SIZE/2, CELL_SIZE/6);
        }
    }
}

void Map::drawMap() const
{
    for (int y = 0; y < this->getHeight(); ++y)
    {
        for (int x = 0; x < this->getWidth(); ++x)
        {
            this->drawCell(x, y);
        }
    }
}

void Map::resize(int w, int h)
{
    ground.assign(h, std::vector<GroundType>(w, GroundType::FLOOR));
    object.assign(h, std::vector<ObjectType>(w, ObjectType::NONE));
    width = w;
    height = h;
}

void Map::setGround(int x, int y, GroundType type)
{
    ground[y][x] = type;
}

void Map::setObject(int x, int y, ObjectType type)
{
    object[y][x] = type;
}

GroundType Map::getGround(int x, int y) const
{
    return ground[y][x];
}

ObjectType Map::getObject(int x, int y) const
{
    return object[y][x];
}

bool Map::isGoal(int x, int y) const
{
    return ground[y][x] == GroundType::GOAL;
}

bool Map::isWall(int x, int y) const
{
    return ground[y][x] == GroundType::WALL;
}

int Map::getWidth() const
{
    return width;
}

int Map::getHeight() const
{
    return height;
}