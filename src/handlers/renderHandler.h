#pragma once

#include <vector>
#include <memory>

#include "../objects/object.h"
#include "../GameState.h"


class RenderHandler
{
    public:
        RenderHandler(std::vector<std::shared_ptr<Object>>& objs, GameState& gameState);
        void draw();

    private:
        std::vector<std::shared_ptr<Object>>& objects;
        GameState& gameState;

};