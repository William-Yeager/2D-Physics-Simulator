#include <raylib.h>
#include "renderHandler.h"

const Color black = {0, 0, 0, 0};

RenderHandler::RenderHandler(std::vector<std::shared_ptr<Object>>& objs, GameState& state)
    : objects(objs)
    , gameState(state)
{}

void RenderHandler::draw()
{
    BeginDrawing();

        ClearBackground(black);

        if(gameState.paused) {
            DrawText("PAUSED", 25, 25, 20, WHITE);
        }

        for(auto& object : objects) {
            object->draw();

            // Only draw projected path if paused
            if(gameState.paused) {
                for (size_t i = 1; i < object->projectedPath.size(); ++i)
                    DrawLineV(object->projectedPath[i - 1], object->projectedPath[i], GRAY);
            }
        }

    EndDrawing();
}