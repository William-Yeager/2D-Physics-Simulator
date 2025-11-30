#include "logicHandler.h"
#include "../global.h"
#include <raylib.h>
#include <cmath>
#include <raymath.h>
#include <iostream>

LogicHandler::LogicHandler(std::vector<std::shared_ptr<Object>>& objs, GameState& state)
    : objects(objs)
    , gameState(state)
{}

void LogicHandler::update()
{
    // Check if logic is paused
    if(gameState.paused) {
        computeFuturePath();
        return;
    }

    // Compute pairwise gravity: O(n²)
    computeGravity(objects);

    // Call Update to move objects
    for (auto& obj : objects)
    {
        obj->update();
    }
}

void LogicHandler::computeFuturePath() 
{
    // No need to run this while the simulation is actually running
    // Only runs while paused since it strains mem

    std::vector<std::shared_ptr<Object>> tempObjects;
    for (auto& obj : objects)
    {
        tempObjects.push_back(obj->clone()); // deep copy
        obj->projectedPath.clear();
    }

    // Iterate through steps
    for(int step = 0; step < projectedPathSteps; step++) 
    {
        computeGravity(tempObjects);

        for (size_t i = 0; i < tempObjects.size(); i++)
        {
            // This might break later when we start doing collision ? not sure how im gonna do that yet
            tempObjects[i]->update();
            objects[i]->projectedPath.push_back(tempObjects[i]->position);
        }
    }
}

void LogicHandler::computeGravity(std::vector<std::shared_ptr<Object>>& objs) 
{
    for (size_t i = 0; i < objs.size(); i++)
    {
        for (size_t j = i + 1; j < objs.size(); j++)
        {
            auto& A = objs[i];
            auto& B = objs[j];

            // Direction vector from A → B
            Vector2 dir = Vector2Subtract(B->position, A->position);
            float dist2 = Vector2LengthSqr(dir);

            if (dist2 < 0.0001f)  
                continue; // avoid infinite force on overlap - CHANGE THIS CAUSE IT DOESNT ACCOUNT FOR OBJECT SIZE

            float dist = sqrtf(dist2);

            // Unit direction vector
            Vector2 unit = Vector2Scale(dir, 1.0f / dist);

            // Newtonian gravity force magnitude
            float force = (G * A->mass * B->mass) / dist2;

            // Accelerations
            Vector2 accelA = Vector2Scale(unit, force / A->mass);
            Vector2 accelB = Vector2Scale(unit, -force / B->mass); // opposite direction

            // Accumulate accelerations
            A->acceleration = Vector2Add(A->acceleration, accelA);
            B->acceleration = Vector2Add(B->acceleration, accelB);
        }
    }

}