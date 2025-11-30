#pragma once
#include "object.h"
#include <raylib.h>

class Ball : public Object
{
public:
    Ball(float xPos = 100, float yPos = 100, float xVel = 0, float yVel = 0);

    void update() override;
    void draw() const override;

    std::shared_ptr<Object> clone() const override {
        return std::make_shared<Ball>(*this);
    }

private:
    int radius;

};