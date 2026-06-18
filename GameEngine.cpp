#include "LevelManager.h"
#include "Map.h"
#include "Player.h"
#include "GameEngine.h"
#include "GameTypes.h"
#include <graphics.h>

void GameEngine::run()
{
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
    loadCurrentLevel();

    while (isRunning)
    {
        processInput();
        update();
        render();
        Sleep(50);
    }

    closegraph();
}

void GameEngine::processInput()
{
    static bool lastUp=false,lastDown=false,lastLeft=false,lastRight=false,lastEsc=false;
    static bool lastR=false, lastN=false;
    
    bool curUp = (GetAsyncKeyState(VK_UP)&0x8000)!=0;
    bool curDown = (GetAsyncKeyState(VK_DOWN)&0x8000)!=0;
    bool curLeft = (GetAsyncKeyState(VK_LEFT)&0x8000)!=0;
    bool curRight = (GetAsyncKeyState(VK_RIGHT)&0x8000)!=0;
    bool curEsc = (GetAsyncKeyState(VK_ESCAPE)&0x8000)!=0;
    bool curR = (GetAsyncKeyState('R')&0x8000)!=0;
    bool curN = (GetAsyncKeyState('N')&0x8000)!=0;
    
    if (!levelCompleted)
    {
        if (curUp && !lastUp) player.tryMove(0,-1,map);
        if (curDown && !lastDown) player.tryMove(0,1,map);
        if (curLeft && !lastLeft) player.tryMove(-1,0,map);
        if (curRight && !lastRight) player.tryMove(1,0,map);
        if (curEsc && !lastEsc) isRunning=false;
    }
    
    // 重置关卡（任何时候有效）
    if (curR && !lastR)
    {
        loadCurrentLevel();
    }

    if (curN && !lastN && levelCompleted)
    {
        this->goToNextLevel();
    }

    lastUp = curUp;
    lastDown = curDown;
    lastLeft = curLeft;
    lastRight = curRight;
    lastEsc = curEsc;
    lastR = curR;
    lastN = curN;
}

void GameEngine::render()
{
    BeginBatchDraw();
    cleardevice();
    map.drawMap();
    if (levelCompleted) {
        settextcolor(YELLOW);
        settextstyle(30, 0, _T("Consolas"));
        outtextxy(WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2, _T("Level Complete!"));
        outtextxy(WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 + 40, _T("Press N for next level"));
    }
    EndBatchDraw();
}

bool GameEngine::checkVictory()
{
    bool res = true;
    for (int y = 0; y < map.getHeight(); ++y)
    {
        for (int x = 0; x < map.getWidth(); ++x)
        {
            if (map.getGround(x, y) == GroundType::GOAL && map.getObject(x, y) != ObjectType::BOX)
                res = false;
        }
    }

    return res;
}

void GameEngine::loadCurrentLevel()
{
    levelManager.loadLevel(currentLevel, map, player);
    levelCompleted = false;
}

void GameEngine::goToNextLevel()
{
    currentLevel++;
    if (!levelManager.loadLevel(currentLevel, map, player))
        isRunning = false;
    else
        levelCompleted = false;
}

void GameEngine::update()
{
    if (!levelCompleted && checkVictory())
    {
        levelCompleted = true;
    }
}

GameEngine::GameEngine() {}