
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

<<<<<<< HEAD
    //Hitbox
=======
>>>>>>> 4f744b4b37577ff6b7b860e395f784ab3456e265
    Rectangle Hitbox = {285, 640, 30, 30};

    float Velocity_y = 0;
    float Gravity = 2000.0f;
    float Jump_force = -400.0f;

    bool On_ground = true;

<<<<<<< HEAD
    // Main game loop
    while (!WindowShouldClose())
    {

        float Delta_time = GetFrameTime();

             // Horizontal movement: one cell per key press
=======
    while (!WindowShouldClose())
    {
        float Delta_time = GetFrameTime();

        // Horizontal movement: one cell per key press
>>>>>>> 4f744b4b37577ff6b7b860e395f784ab3456e265
        if (IsKeyPressed(KEY_A))
            Hitbox.x -= Cell_size;

        if (IsKeyPressed(KEY_D))
            Hitbox.x += Cell_size;

        // Grid boundaries
        float Min_x = Grid_x;
        float Max_x = Grid_x + (Columns * Cell_size) - Hitbox.width;

        if (Hitbox.x < Min_x) Hitbox.x = Min_x;
        if (Hitbox.x > Max_x) Hitbox.x = Max_x;

        // Jump
        if (IsKeyPressed(KEY_W) && On_ground)
        {
            Velocity_y = Jump_force;
            On_ground = false;
        }

        // Gravity
        Velocity_y += Gravity * Delta_time;
        Hitbox.y += Velocity_y * Delta_time;

        // Ground collision
        float Ground_y = Grid_y + (Rows * Cell_size) - Hitbox.height;

        if (Hitbox.y >= Ground_y)
        {
            Hitbox.y = Ground_y;
            Velocity_y = 0;
            On_ground = true;
        }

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

<<<<<<< HEAD

        DrawRectangleRec(Hitbox, BLANK);

=======
        // Draw character hitbox
        DrawRectangleRec(Hitbox, BLANK);
>>>>>>> 4f744b4b37577ff6b7b860e395f784ab3456e265
        DrawRectangleLinesEx(Hitbox, 2, RED);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
