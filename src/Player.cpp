#include "LevelManager.h"
#include "Map.h"
#include "Player.h"
#include "GameEngine.h"
#include "GameTypes.h"
#include <graphics.h>
#include <fstream>
#include <string>

void Player::setPosition(int nx, int ny)
{
    x = nx;
    y = ny;
}

bool Player::tryMove(int dx, int dy, Map& map)
{
    int nx = x + dx;
    int ny = y + dy;

    if (nx < 0 || nx >= map.getWidth() || ny < 0 || ny >= map.getHeight())
        return false;
    
    if (map.getGround(nx, ny) == GroundType::WALL)
        return false;
    
    if (map.getObject(nx, ny) == ObjectType::NONE)
    {
        map.setObject(nx, ny, ObjectType::PLAYER);
        map.setObject(x, y, ObjectType::NONE);
    }
    else if (map.getObject(nx, ny) == ObjectType::BOX)
    {
        int nnx = nx + dx;
        int nny = ny + dy;
        if (nnx < 0 || nnx >= map.getWidth() || nny < 0 || nny >= map.getHeight())
            return false;
        if (map.getGround(nnx, nny) == GroundType::WALL)
            return false;
        if (map.getObject(nnx, nny) != ObjectType::NONE)
            return false;
        map.setObject(nnx, nny, ObjectType::BOX);
        map.setObject(nx, ny, ObjectType::PLAYER);
        map.setObject(x, y, ObjectType::NONE);
    }
    this->setPosition(nx, ny);
    return true;
}