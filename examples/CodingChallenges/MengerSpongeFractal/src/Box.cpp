#include "raylib.h"

#include <vector>
#include <stdlib.h>

#include "Box.h"

Box::Box(float _x, float _y, float _z, float _r)
{
    position = {_x, _y, _z};
    r = _r;
}

std::vector<Box> Box::generate()
{
    std::vector<Box> boxes;

    for(int x = -1; x < 2; x++)
    {
        for(int y = -1; y < 2; y++)
        {
            for(int z = -1; z < 2; z++)
            {
                int sum = abs(x) + abs(y) + abs(z);

                if(sum > 1)
                {
                    float new_r = r / 3;
                    Box b = Box(position.x + x * new_r, position.y + y * new_r, position.z + z * new_r, new_r);
                    boxes.push_back(b);
                }
            }
        }
    }

    return boxes;
}

void Box::show()
{
    DrawCube({(static_cast<float>(position.x)), static_cast<float>(position.y), static_cast<float>(position.z)}, r, r, r, {255, 255, 255, 100});
}