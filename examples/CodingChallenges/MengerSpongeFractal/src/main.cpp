/*
Based on the coding train video:
https://www.youtube.com/watch?v=AaGK-fj-BAM&list=PLRqwX-V7Uu6ZiZxtDDRCi6uhfTH4FilpH&index=3

I haven't added lights which is the last step as need shaders to do this.
*/

#include "raylib.h"

#include <vector>

#include "Box.h"

RenderTexture2D canvas;

Box b;

std::vector<Box> sponge;

Camera3D camera = { 0 };

void setup()
{
    // Specify the screen width and height
    const int screen_width = 400;
    const int screen_height = 400;

    // Initialise the window
    InitWindow(screen_width, screen_height, "Raylib Starter Project");
    SetTargetFPS(60);

    // Create a texture to draw to
    canvas = LoadRenderTexture(screen_width, screen_height);

    camera.position = (Vector3) { 10.0f, 10.0f, 10.0f };
    camera.target = (Vector3) {0.0f, 0.0f, 0.0f };
    camera.up = (Vector3) { 0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    b = Box(0, 0, 0, 5);
    sponge.push_back(b);
}

void draw()
{
    // This is drawn every frame - put drawing calls here
    ClearBackground({51, 51, 51, 255});

    BeginMode3D(camera);
        for(Box b : sponge)
        {
            b.show();
        }
    EndMode3D();

    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        std::vector<Box> next;

        for(Box b : sponge)
        {
            std::vector<Box> new_boxes = b.generate();
            next.insert(next.end(), new_boxes.begin(), new_boxes.end());
        }
        
        sponge = next; 
    }

    UpdateCamera(&camera, CAMERA_ORBITAL);

}

int main()
{
    setup();

    while(!WindowShouldClose())
    {
        BeginTextureMode(canvas);
        draw();
        EndTextureMode();

        // Draw the frame to the screen
        BeginDrawing();

        DrawTextureRec(
            canvas.texture,
            {0, 0, (float)canvas.texture.width, -(float)canvas.texture.height},
            {0, 0},
            WHITE
        );

        EndDrawing();
    }

    // Clean up after ourselves
    UnloadRenderTexture(canvas);
    CloseWindow();

    return 0;
}