#pragma once

#include <vector>
#include <memory>

#include "../objects/object.h"
#include "../GameState.h"


class LogicHandler
{
    public:
        LogicHandler(std::vector<std::shared_ptr<Object>>& objs, GameState& gameState);
        void update();
        void computeGravity(std::vector<std::shared_ptr<Object>>& objs);
        void computeFuturePath();

    private:
        std::vector<std::shared_ptr<Object>>& objects;
        GameState& gameState;

};