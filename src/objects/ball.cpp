#include "ball.h"
#include <raylib.h>
#include <iostream>
#include <vector>
#include <memory>

Ball::Ball(float xPos, float yPos, float xVel, float yVel) 
    : radius(5) 
{
    position = {xPos, yPos};
    velocity = {xVel, yVel};
    acceleration = {0.0f, 0.0f};
    mass = 1500.0f;
}

void Ball::update() 
{
    // Integrate Motion
    velocity.x += acceleration.x;
    velocity.y += acceleration.y;

    position.x += velocity.x;
    position.y += velocity.y;

    // Reset Accelerations for next loop
    acceleration = {0.0f, 0.0f};
}

void Ball::draw() const
{
    DrawCircle(position.x, position.y, radius, WHITE);
}