#pragma once

#include <raylib.h>
#include <vector>
#include <memory>

class Object {
    public:
        virtual void update() = 0;
        virtual void draw() const = 0;
        virtual std::shared_ptr<Object> clone() const = 0;
        virtual ~Object() = default;

        Vector2 position;
        Vector2 velocity;
        Vector2 acceleration;
        float mass;

        std::vector<Vector2> projectedPath;
};