#pragma once

enum class GroundType
{
    WALL = 0,
    FLOOR = 1,
    GOAL = 2
};

enum class ObjectType
{
    NONE = 0,
    PLAYER = 1,
    BOX = 2
};

const int CELL_SIZE = 40;
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;