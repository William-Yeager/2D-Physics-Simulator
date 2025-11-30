#pragma once

#include <vector>
#include <memory>

#include "../objects/object.h"
#include "../GameState.h"
#include "../objects/ball.h"


class IOHandler
{
    public:
        IOHandler(std::vector<std::shared_ptr<Object>>& objs, GameState& gameState);
        void update();

    private:
        std::vector<std::shared_ptr<Object>>& objects;
        GameState& gameState;

};