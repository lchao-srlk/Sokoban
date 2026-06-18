#include <graphics.h>
#include <windows.h>
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include "GameEngine.h"
#include "GameTypes.h"
#include "LevelManager.h"
#include "Map.h"
#include "Player.h"

int main()
{
    GameEngine gameEngine;

    gameEngine.run();

    return 0;
}