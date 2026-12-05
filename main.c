#include "raylib.h"

int main()
{
    const int Window_width = 1200;
    const int Window_height = 1400;

    InitWindow(Window_width, Window_height, "Modified Tetris");
    SetTargetFPS(60);

    // 1. Load BOTH Idle and Dash textures
    Texture2D Idle_sprite = LoadTexture(
        TextFormat("%s/Sprite_sheets/cs11_cv2.png", GetApplicationDirectory())
    );
    if (!IsTextureValid(Idle_sprite))
    {
        Idle_sprite = LoadTexture("Sprite_sheets/cs11_cv2.png");
    }
    if (!IsTextureValid(Idle_sprite))
    {
        TraceLog(LOG_ERROR, "Idle sprite not found. Tried: %s/Sprite_sheets/cs11_cv2.png", GetApplicationDirectory());
    }

    Texture2D Dash_sprite = LoadTexture(
        TextFormat("%s/Sprite_sheets/cs11_fcdv1.png", GetApplicationDirectory())
    );
    if (!IsTextureValid(Dash_sprite))
    {
        Dash_sprite = LoadTexture("Sprite_sheets/cs11_fcdv1.png");
    }
    if (!IsTextureValid(Dash_sprite))
    {
        TraceLog(LOG_ERROR, "Dash sprite not found. Tried: %s/Sprite_sheets/cs11_fcdv1.png", GetApplicationDirectory());
    }

    // Sprite dimensions & animation variables
    const int Character_frame_width = 50;
    const int Character_frame_height = 50;
    const float Character_sprite_width = 15.0f;
    const float Character_sprite_height = 26.0f;

    const int Idle_frame_count = 16;
    const int Dash_frame_count = 16;

    float Animation_time = 0.0f;
    int Character_frame = 0;
    bool Facing_right = true;

    // Exact 16-frame pacing ratio scaled to 0.500 seconds
    const float Dash_total_duration = 0.500f;
    const float Dash_durations[16] = {
        (75.0f  / 710.0f) * Dash_total_duration,
        (100.0f / 710.0f) * Dash_total_duration,
        (100.0f / 710.0f) * Dash_total_duration,
        (50.0f  / 710.0f) * Dash_total_duration,
        (50.0f  / 710.0f) * Dash_total_duration,
        (30.0f  / 710.0f) * Dash_total_duration,
        (25.0f  / 710.0f) * Dash_total_duration,
        (15.0f  / 710.0f) * Dash_total_duration,
        (15.0f  / 710.0f) * Dash_total_duration,
        (25.0f  / 710.0f) * Dash_total_duration,
        (25.0f  / 710.0f) * Dash_total_duration,
        (25.0f  / 710.0f) * Dash_total_duration,
        (25.0f  / 710.0f) * Dash_total_duration,
        (50.0f  / 710.0f) * Dash_total_duration,
        (50.0f  / 710.0f) * Dash_total_duration,
        (50.0f  / 710.0f) * Dash_total_duration
    };

    // Grid implementation (Visual background & playfield boundaries)
    const int Rows = 20;
    const int Columns = 10;
    const int Cell_size = 65;
    const float Cell_scale = Cell_size / 30.0f;
    const float Character_draw_scale = 1.7f;
    const float Character_draw_height = Cell_size * Character_draw_scale;

    const int Grid_x = (Window_width - Columns * Cell_size) / 2;
    const int Grid_y = (Window_height - Rows * Cell_size) / 2;

    int Grid[20][10] = {0};

    // Hitbox (Moves freely, stays synced with the sprite, ready for death/hazard checks)
    Rectangle Hitbox = {
        Grid_x + (Columns * Cell_size - Cell_size) / 2.0f,
        Grid_y + (Rows - 2) * Cell_size,
        Cell_size,
        Cell_size
    };

    // Free-movement dash settings
    bool Is_dashing = false;
    float Dash_distance = (float)Cell_size; // Total distance covered in 1 dash

    float Velocity_y = 0;
    float Gravity = 2000.0f * Cell_scale;
    float Jump_force = -400.0f * Cell_scale;

    bool On_ground = true;

    // Main game loop
    while (!WindowShouldClose())
    {
        float Delta_time = GetFrameTime();

        float Min_x = Grid_x;
        float Max_x = Grid_x + (Columns * Cell_size) - Hitbox.width;

        // Trigger dash (can activate on ground or mid-jump, prevents interrupting mid-dash)
        if (!Is_dashing)
        {
            if (IsKeyPressed(KEY_A))
            {
                Facing_right = false;
                Is_dashing = true;
                Character_frame = 0;
                Animation_time = 0.0f;
            }

            if (IsKeyPressed(KEY_D))
            {
                Facing_right = true;
                Is_dashing = true;
                Character_frame = 0;
                Animation_time = 0.0f;
            }
        }

        // 2. Animation & Free Horizontal Movement
        if (Is_dashing)
        {
            Animation_time += Delta_time;

            // Advance through your 16 custom-timed frames
            while (Character_frame < Dash_frame_count && Animation_time >= Dash_durations[Character_frame])
            {
                Animation_time -= Dash_durations[Character_frame];
                Character_frame++;
            }

            if (Character_frame >= Dash_frame_count)
            {
                // Dash finished: switch back to idle animation
                Is_dashing = false;
                Character_frame = 0;
                Animation_time = 0.0f;
            }
            else
            {
                // Move Hitbox.x freely in sync with the frame progression
                float Frame_step = (Dash_distance / (float)Dash_frame_count) * (Delta_time / Dash_durations[Character_frame]);
                Hitbox.x += Facing_right ? Frame_step : -Frame_step;
            }
        }
        else
        {
            // Play 0.1s looping idle animation when standing still
            Animation_time += Delta_time;

            if (Animation_time >= 0.1f)
            {
                Animation_time -= 0.1f;
                Character_frame = (Character_frame + 1) % Idle_frame_count;
            }
        }

        // Playfield boundary clamp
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

        // 3. Pick active sprite sheet (Dash vs. Idle) drawn directly on Hitbox
        Texture2D Current_sprite = Is_dashing ? Dash_sprite : Idle_sprite;

        if (IsTextureValid(Current_sprite))
        {
            Rectangle Source;
            Rectangle Destination;

            if (Is_dashing)
            {
                // --- 2ND ANIMATION (DASH) DESTINATION & CROPPING ---
                float Dash_sprite_width = 25.0f;    // Width inside 50x50 cell
                float Dash_sprite_height = 26.0f;   // Height inside 50x50 cell
                float Dash_offset_x = 12.0f;        // X offset inside 50x50 cell
                float Dash_offset_y = 20.0f;        // Y offset inside 50x50 cell

                float Dash_draw_scale = 1.7f;       // Screen scale multiplier
                float Dash_draw_height = Cell_size * Dash_draw_scale;
                float Dash_draw_width = Dash_draw_height * Dash_sprite_width / Dash_sprite_height;

                float Dash_nudge_x = -25.0f;        // Fine-tune horizontal center
                float Dash_nudge_y = 5.0f;          // Fine-tune vertical center

                Source = (Rectangle){
                    Character_frame * Character_frame_width + Dash_offset_x,
                    Dash_offset_y,
                    Facing_right ? Dash_sprite_width : -Dash_sprite_width,
                    Dash_sprite_height
                };

                Destination = (Rectangle){
                    Hitbox.x + (Hitbox.width - Dash_draw_width) / 2.0f + (Facing_right ? Dash_nudge_x : -Dash_nudge_x),
                    Hitbox.y + Hitbox.height - Dash_draw_height + Dash_nudge_y,
                    Dash_draw_width,
                    Dash_draw_height
                };
            }
            else
            {
                // --- 1ST ANIMATION (IDLE) DESTINATION & CROPPING ---
                float Draw_width = Character_draw_height * Character_sprite_width / Character_sprite_height;

                Source = (Rectangle){
                    Character_frame * Character_frame_width + 18,
                    20,
                    Facing_right ? Character_sprite_width : -Character_sprite_width,
                    Character_sprite_height
                };

                Destination = (Rectangle){
                    Hitbox.x + (Hitbox.width - Draw_width) / 2.0f,
                    Hitbox.y + Hitbox.height - Character_draw_height,
                    Draw_width,
                    Character_draw_height
                };
            }

            DrawTexturePro(
                Current_sprite,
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

    // 4. Unload both textures
    UnloadTexture(Idle_sprite);
    UnloadTexture(Dash_sprite);

    CloseWindow();

    return 0;
}
