#include "star.h"

#include "helper.h"

#include "raylib.h"

Star::Star()
{
    x = GetRandomValue(-GetScreenWidth(), GetScreenWidth());
    y = GetRandomValue(-GetScreenHeight(), GetScreenHeight());
    z = GetRandomValue(0, 600);
    pz = z;
}

void Star::update()
{
    z = z - 10;

    if(z < 1)
    {
        x = GetRandomValue(-GetScreenWidth(), GetScreenWidth());
        y = GetRandomValue(-GetScreenHeight(), GetScreenHeight());
        z = GetRandomValue(0, 600);
        pz = z;
    }
}
    
void Star::show()
{
    float sx = remap(x / z, 0, 1, 0, GetScreenWidth());
    float sy = remap(y / z, 0, 1, 0, GetScreenHeight());

    float r = remap(z, 0, GetScreenWidth(), 16, 0);
    //DrawEllipse(sx, sy, r, r, WHITE);

    float px  = remap(x / pz, 0, 1, 0, GetScreenWidth());
    float py  = remap(y / pz, 0, 1, 0, GetScreenHeight());

    pz = z;

    DrawLine(px, py, sx, sy, WHITE); 
}