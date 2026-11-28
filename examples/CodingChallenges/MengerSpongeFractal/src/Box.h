#pragma once

#include "raylib.h"

class Box
{
public:
    Vector3 position;
    float r;

    Box(float _x = 0, float _y = 0, float _z = 0, float _r = 0);
    std::vector<Box> generate();
    void show();
};