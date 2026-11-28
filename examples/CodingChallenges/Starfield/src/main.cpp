#include "raylib.h"

#include "star.h"

Star stars[1000];

RenderTexture2D canvas;

Camera2D camera = { 0 };

void setup()
{
    // Specify the screen width and height
    const int screen_width = 800;
    const int screen_height = 800;

    // Initialise the window
    InitWindow(screen_width, screen_height, "Raylib Starter Project");
    SetTargetFPS(60);

    // Create a texture to draw to
    canvas = LoadRenderTexture(screen_width, screen_height);

    for(int i = 0; i < sizeof(stars) / sizeof(stars[0]); i++)
    {
        stars[i] = Star();    
    }

    camera.offset = (Vector2) { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    camera.target = (Vector2) { 0.0f, 0.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
}

void draw()
{
    // This is drawn every frame - put drawing calls here
    ClearBackground(BLACK);

    BeginMode2D(camera);
        for(int i = 0; i < sizeof(stars) / sizeof(stars[0]); i++)
        {
            stars[i].update();
            stars[i].show();
        }
    EndMode2D();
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