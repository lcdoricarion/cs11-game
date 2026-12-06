#include "raylib.h"

const int Block_cells[7][8] = {
    {0, 0, 1, 0, 2, 0, 3, 0},
    {0, 0, 0, 1, 1, 1, 2, 1},
    {2, 0, 0, 1, 1, 1, 2, 1},
    {0, 0, 1, 0, 0, 1, 1, 1},
    {1, 0, 2, 0, 0, 1, 1, 1},
    {1, 0, 0, 1, 1, 1, 2, 1},
    {0, 0, 1, 0, 1, 1, 2, 1}
};

const int Block_widths[7] = {4, 3, 3, 2, 3, 3, 3};

const Color Block_colors[7] = {
    SKYBLUE, BLUE, ORANGE, YELLOW, GREEN, PURPLE, RED
};

int Can_place_block(int [20][10], int, int, int); 
void Place_block(int [20][10], int, int, int);
void Clear_full_rows(int [20][10]);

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
    int Facing_right = 1;

    //Grid implementation
    const int Rows = 20;
    const int Columns = 10;
    const int Cell_size = 65;
    const float Cell_scale = Cell_size / 30.0f;
    const float Character_draw_scale = 1.7f;
    const float Character_draw_height = Cell_size * Character_draw_scale;

    const int Grid_x = (Window_width - Columns * Cell_size) / 2;
    const int Grid_y = (Window_height - Rows * Cell_size) / 2;

    int Grid[20][10] = {0};

    int Falling_piece = GetRandomValue(0, 6);
    int Falling_x = (Columns - Block_widths[Falling_piece]) / 2;
    int Falling_y = 0;
    float Block_fall_timer = 0.0f;
    const float Block_fall_interval = 0.5f;
    int Game_over = 0;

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

    int On_ground = 1;

    // Main game loop
    while (!WindowShouldClose())
    {

        float Delta_time = GetFrameTime();

        if (!Game_over)
        {
            Block_fall_timer += Delta_time;
            while (Block_fall_timer >= Block_fall_interval && !Game_over)
            {
                Block_fall_timer -= Block_fall_interval;
                if (Can_place_block(Grid, Falling_piece, Falling_x, Falling_y + 1))
                {
                    Falling_y++;
                }
                else
                {
                    Place_block(Grid, Falling_piece, Falling_x, Falling_y);
                    Clear_full_rows(Grid);

                    Falling_piece = GetRandomValue(0, 6);
                    Falling_x = (Columns - Block_widths[Falling_piece]) / 2;
                    Falling_y = 0;
                    if (!Can_place_block(Grid, Falling_piece, Falling_x, Falling_y))
                    {
                        Game_over = 1;
                    }
                }
            }
        }

             // Horizontal movement: one cell per key press
             if (IsKeyPressed(KEY_A)) {
            Hitbox.x -= Cell_size;
                 Facing_right = 0;
             }

             if (IsKeyPressed(KEY_D)) {
            Hitbox.x += Cell_size;
                 Facing_right = 1;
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
            On_ground = 0;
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
            On_ground = 1;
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

                if (Grid[Row][Column] != 0)
                {
                    DrawRectangle(
                        Grid_x + (Column * Cell_size) + 1,
                        Grid_y + (Row * Cell_size) + 1,
                        Cell_size - 2,
                        Cell_size - 2,
                        Block_colors[Grid[Row][Column] - 1]
                    );
                }
            }
        }

        if (!Game_over)
        {
            for (int Cell = 0; Cell < 4; Cell++)
            {
                int Column = Falling_x + Block_cells[Falling_piece][Cell * 2];
                int Row = Falling_y + Block_cells[Falling_piece][Cell * 2 + 1];
                DrawRectangle(
                    Grid_x + (Column * Cell_size) + 1,
                    Grid_y + (Row * Cell_size) + 1,
                    Cell_size - 2,
                    Cell_size - 2,
                    Block_colors[Falling_piece]
                );
            }
        }

        if (Game_over)
        {
            DrawText("GAME OVER", Grid_x + 45, Grid_y + 340, 24, WHITE);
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

int Can_place_block(int Grid[20][10], int Piece_index, int Piece_x, int Piece_y)
{
    for (int Cell = 0; Cell < 4; Cell++)
    {
        int X = Piece_x + Block_cells[Piece_index][Cell * 2];
        int Y = Piece_y + Block_cells[Piece_index][Cell * 2 + 1];
        if (X < 0 || X >= 10 || Y < 0 || Y >= 20 || Grid[Y][X] != 0)
        {
            return 0;
        }
    }

    return 1;
}

void Place_block(int Grid[20][10], int Piece_index, int Piece_x, int Piece_y)
{
    for (int Cell = 0; Cell < 4; Cell++)
    {
        int X = Piece_x + Block_cells[Piece_index][Cell * 2];
        int Y = Piece_y + Block_cells[Piece_index][Cell * 2 + 1];
        Grid[Y][X] = Piece_index + 1;
    }
}

void Clear_full_rows(int Grid[20][10])
{
    for (int Row = 19; Row >= 0; Row--)
    {
        int Is_full = 1;
        for (int Column = 0; Column < 10; Column++)
        {
            if (Grid[Row][Column] == 0)
            {
                Is_full = 0;
                break;
            }
        }

        if (Is_full)
        {
            for (int Move_row = Row; Move_row > 0; Move_row--)
            {
                for (int Column = 0; Column < 10; Column++)
                {
                    Grid[Move_row][Column] = Grid[Move_row - 1][Column];
                }
            }
            for (int Column = 0; Column < 10; Column++)
            {
                Grid[0][Column] = 0;
            }
            Row++;
        }
    }
}
