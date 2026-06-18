#pragma once
#include "Map.h"

class Player {
public:
    Player() = default;

    void setPosition(int x, int y);
    int getX() const { return x; }
    int getY() const { return y; }

    bool tryMove(int dx, int dy, Map& map);

private:
    int x = 0;
    int y = 0;
};