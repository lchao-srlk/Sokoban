#include "LevelManager.h"
#include "Map.h"
#include "Player.h"
#include "GameEngine.h"
#include "GameTypes.h"
#include <graphics.h>
#include <fstream>
#include <string>

bool LevelManager::loadLevel(int levelIndex, Map& map, Player& player)
{
    std::fstream file("../levels.txt");
    if (!file.is_open()) return false;

    std::string line;
    bool found = false;
    int level;
    int w, h;

    while (std::getline(file, line))
    {
        if (line == "[levels]")
        {
            file >> level;
            if (level == levelIndex)
            {
                file >> w >> h;
                map.resize(w, h);
                found = true;
                break;
            }
        }
    }

    if (!found) return false;
    
    int val;
    for (int y = 0; y < map.getHeight(); ++y)
    {
        for (int x = 0; x < map.getWidth(); ++x)
        {
            file >> val;
            map.setGround(x, y, (GroundType)val);
        }
    }

    int px, py;
    file >> px >> py;
    player.setPosition(px, py);
    map.setObject(player.getX(), player.getY(), ObjectType::PLAYER);

    int boxCount;
    file >> boxCount;
    int bx, by;
    for (int i = 0; i < boxCount; ++i)
    {
        file >> bx >> by;
        map.setObject(bx, by, ObjectType::BOX);
    }

    return true;
}