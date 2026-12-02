
#include "raylib.h"

int main()
{
    const int Window_width = 600;
    const int Window_height = 800;

    InitWindow(Window_width, Window_height, "Modified Tetris");
    SetTargetFPS(60);

    const int Rows = 20;
    const int Columns = 10;
    const int Cell_size = 30;

    const int Grid_x = 150;
    const int Grid_y = 100;

    int Grid[20][10] = {0};

    // Character hitbox
    Rectangle Hitbox = {280, 400, 30, 30};
    float Speed = 200.0f;

    while (!WindowShouldClose())
    {
        float Delta_time = GetFrameTime();

        // Movement
        if (IsKeyDown(KEY_W)) Hitbox.y -= Speed * Delta_time;
        if (IsKeyDown(KEY_S)) Hitbox.y += Speed * Delta_time;
        if (IsKeyDown(KEY_A)) Hitbox.x -= Speed * Delta_time;
        if (IsKeyDown(KEY_D)) Hitbox.x += Speed * Delta_time;

        BeginDrawing();

        ClearBackground(BLACK);

        // Draw grid
        for (int Row = 0; Row < Rows; Row++)
        {
            for (int Column = 0; Column < Columns; Column++)
            {
                DrawRectangle(
                    Grid_x + (Column * Cell_size),
                    Grid_y + (Row * Cell_size),
                    Cell_size,
                    Cell_size,
                    DARKGRAY
                );

                DrawRectangleLines(
                    Grid_x + (Column * Cell_size),
                    Grid_y + (Row * Cell_size),
                    Cell_size,
                    Cell_size,
                    GRAY
                );
            }
        }

        // Draw character placeholder
        DrawRectangleRec(Hitbox, BLANK);

        // Draw hitbox overlay
        DrawRectangleLinesEx(Hitbox, 2, RED);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
