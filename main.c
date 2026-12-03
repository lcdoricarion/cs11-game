#include "raylib.h"

int main()
{
    const int Window_width = 1200;
    const int Window_height = 1400;

    InitWindow(Window_width, Window_height, "Modified Tetris");
    SetTargetFPS(60);

    //Sprite implementation
    Texture2D Character = LoadTexture(
        TextFormat("%s/sprites/cs11_cv2.png", GetApplicationDirectory())
    );
    if (!IsTextureValid(Character))
    {
        Character = LoadTexture("sprites/cs11_cv2.png");
    }
    if (!IsTextureValid(Character))
    {
        TraceLog(LOG_ERROR, "Character sprite not found. Tried: %s/sprites/cs11_cv2.png", GetApplicationDirectory());
    }

    const int Character_frame_width = 50;
    const int Character_frame_height = 50;
    const int Character_frame_count = 16;
    const float Character_sprite_width = 15.0f;
    const float Character_sprite_height = 26.0f;
    float Animation_time = 0.0f;
    int Character_frame = 0;
    bool Facing_right = true;

    //Grid implementation
    const int Rows = 20;
    const int Columns = 10;
    const int Cell_size = 65;
    const float Cell_scale = Cell_size / 30.0f;
    const float Character_draw_scale = 1.5f;
    const float Character_draw_height = Cell_size * Character_draw_scale;

    const int Grid_x = (Window_width - Columns * Cell_size) / 2;
    const int Grid_y = (Window_height - Rows * Cell_size) / 2;

    int Grid[20][10] = {0};

    //Hitbox
    Rectangle Hitbox = {
        Grid_x + (Columns * Cell_size - Cell_size) / 2.0f,
        Grid_y + (Rows - 2) * Cell_size,
        Cell_size,
        Cell_size
    };

    float Velocity_y = 0;
    float Gravity = 2000.0f * Cell_scale;
    float Jump_force = -400.0f * Cell_scale;

    bool On_ground = true;

    // Main game loop
    while (!WindowShouldClose())
    {

        float Delta_time = GetFrameTime();

             // Horizontal movement: one cell per key press
             if (IsKeyPressed(KEY_A)) {
            Hitbox.x -= Cell_size;
                 Facing_right = false;
             }

             if (IsKeyPressed(KEY_D)) {
            Hitbox.x += Cell_size;
                 Facing_right = true;
             }

             Animation_time += Delta_time;
             if (Animation_time >= 0.1f)
             {
                 Animation_time -= 0.1f;
                 Character_frame = (Character_frame + 1) % Character_frame_count;
             }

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

        if (IsTextureValid(Character))
        {
            Rectangle Source = {
                Character_frame * Character_frame_width +18,
                20,
                Facing_right ? Character_sprite_width : -Character_sprite_width,
                Character_sprite_height
            };

            float Draw_width = Character_draw_height * Character_sprite_width / Character_sprite_height;
            Rectangle Destination = {
                Hitbox.x + (Hitbox.width - Draw_width) / 2,
                Hitbox.y + Hitbox.height - Character_draw_height,
                Draw_width,
                Character_draw_height
            };

            DrawTexturePro(
                Character,
                Source,
                Destination,
                (Vector2){0, 0},
                0,
                WHITE
            );
        }
        else
        {
            DrawRectangleRec(Hitbox, SKYBLUE);
        }

        EndDrawing();
    }

    UnloadTexture(Character);

    CloseWindow();

    return 0;
}
