#include "objects/ball.h"
#include "objects/object.h"
#include "global.h"
#include "GameState.h"

#include "handlers/logicHandler.h"
#include "handlers/renderHandler.h"
#include "handlers/ioHandler.h"

#include <vector>
#include <memory>
#include <raylib.h>

void initObjects(std::vector<std::shared_ptr<Object>>& objects) 
{
    objects.push_back(std::make_shared<Ball>(100, 100, 2.5f, 0.0f));
    objects.push_back(std::make_shared<Ball>(450, 350));
    objects.push_back(std::make_shared<Ball>(200, 200));
}

int main() 
{
    // Inits

    InitWindow(screenWidth, screenHeight, "Gravity Sim");
    SetTargetFPS(60);

    std::vector<std::shared_ptr<Object>> objects;
    GameState state;

    initObjects(objects);

    RenderHandler renderer(objects, state);
    LogicHandler logic(objects, state);
    IOHandler io(objects, state);


    // Main Loop

    while (!WindowShouldClose())
    {
        io.update();
        logic.update();
        renderer.draw();
    }
    
    CloseWindow();
    return 0;
}