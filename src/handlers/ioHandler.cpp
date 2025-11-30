#include "ioHandler.h"

#include <iostream>
#include <raylib.h>


IOHandler::IOHandler(std::vector<std::shared_ptr<Object>>& objs, GameState& state)
    : objects(objs)
    , gameState(state)
{}

void IOHandler::update() {

    // Pause
    if (IsKeyPressed(KEY_SPACE)) {
        gameState.paused = !gameState.paused;
    }

    // Add object with click
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 pos = GetMousePosition();
        objects.push_back(std::make_shared<Ball>(pos.x, pos.y));
    }

}