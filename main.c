#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int Block_cells[8][10] = {
    {0, 0, 1, 0, 2, 0, 3, 0},
    {0, 0, 0, 1, 1, 1, 2, 1},
    {2, 0, 0, 1, 1, 1, 2, 1},
    {0, 0, 1, 0, 0, 1, 1, 1},
    {1, 0, 2, 0, 0, 1, 1, 1},
    {1, 0, 0, 1, 1, 1, 2, 1},
    {0, 0, 1, 0, 1, 1, 2, 1},
    {0, 0, 0, 1, 0, 2, 0, 3, 0, 4}
};

const int Block_cell_counts[8] = {4, 4, 4, 4, 4, 4, 4, 5};
const int Block_widths[8] = {4, 3, 3, 2, 3, 3, 3, 1};
const int Block_heights[8] = {1, 2, 2, 2, 2, 2, 2, 5};

const Color Block_colors[8] = {
    SKYBLUE, BLUE, ORANGE, YELLOW, GREEN, PURPLE, RED, PINK
};

// func declarations
int Can_place_block(int [20][10], int [5][2], int, int, int); 
void Place_block(int [20][10], int [5][2], int, int, int, int);
void Clear_full_rows(int [20][10]);
Texture2D LoadSprite(const char relativePath[]);
int Check_grid_collision(Rectangle, int [20][10], int, int, int, Rectangle *);

int main() {
    const int Window_width = 800;
    const int Window_height = 900;

    InitWindow(Window_width, Window_height, "Modified Tetris");
    SetTargetFPS(60);

    //Sprite implementation
    Texture2D Character = LoadSprite("sprites/cs11_cv2.png");
    Texture2D Dash_Character = LoadSprite("sprites/cs11_fcdv2.png");
    
    // animation setup(will be changed to a struct later)
    const int Frame_size = 50;
    const int Character_frame_count = 16;
    float Animation_time = 0.0f;
    int Character_frame = 0;
    int Facing_right = 1;
    //dash animation setup
    const int Dash_frame_count = 9;
    const float Dash_frame_speed = 0.040f; // 45 ms per frame
    const float Dash_duration = Dash_frame_count * Dash_frame_speed; // 0.45s total

    int Is_dashing = 0;
    float Dash_timer = 0.0f;
    float Dash_start_x = 0.0f;
    float Dash_target_x = 0.0f;
    int Dash_frame = 0;

    //Grid implementation
    const int Rows = 20;
    const int Columns = 10;
    const int Cell_size = 40;
    const float Cell_scale = Cell_size / 40.0f;
    const float Character_draw_scale = 1.7f;
    const float Character_draw_height = Cell_size * Character_draw_scale;


    // Full-cell draw scaling (should prevent dash clipping)
    const float Sprite_scale = Character_draw_height / 26.0f;
    const float Scaled_frame_size = Frame_size * Sprite_scale;
    const float Bottom_padding = 4.0f * Sprite_scale;

    const int Grid_x = (Window_width - Columns * Cell_size) / 2;
    const int Grid_y = (Window_height - Rows * Cell_size) / 2;

    

    int Grid[20][10] = {0};

    int Falling_piece = GetRandomValue(0, 7);
    int Next_piece = GetRandomValue(0, 7);
    int Falling_x = (Columns - Block_widths[Falling_piece]) / 2;
    int Falling_y = 0;
    
    // Coordinates of the currently falling block. (change when it rotates)
    int Active_cells[5][2] = {0};
    int Active_width = Block_widths[Falling_piece];
    int Active_height = Block_heights[Falling_piece];
    
    for (int Cell = 0; Cell < Block_cell_counts[Falling_piece]; Cell++){
        Active_cells[Cell][0] = Block_cells[Falling_piece][Cell * 2];
        Active_cells[Cell][1] = Block_cells[Falling_piece][Cell * 2 + 1];
    }
    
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
    float Jump_force = -425.0f * Cell_scale;

    int On_ground = 1;

    // Main game loop
    while (!WindowShouldClose()) {

        float Delta_time = GetFrameTime();
        
        if (!Game_over)
        {
            // Left Arrow
            if (IsKeyPressed(KEY_LEFT)) {
                if (Can_place_block(Grid, Active_cells,
                    Block_cell_counts[Falling_piece], Falling_x - 1, Falling_y)) {
                    Falling_x--;
                }
            }
            
            //Right Arrow
            if (IsKeyPressed(KEY_RIGHT)) {
                if (Can_place_block(Grid, Active_cells,
                    Block_cell_counts[Falling_piece], Falling_x + 1, Falling_y)) {
                    Falling_x++;
                }
            }
            
            //Up Arrow
            if (IsKeyPressed(KEY_UP)) {
                int Rotated_cells[5][2] = {0};
                int New_width = Active_height;
                int New_height = Active_width;

                for (int Cell = 0; Cell < Block_cell_counts[Falling_piece]; Cell++) {
                    int Old_x = Active_cells[Cell][0];
                    int Old_y = Active_cells[Cell][1];

                    Rotated_cells[Cell][0] = Active_height - 1 - Old_y;
                    Rotated_cells[Cell][1] = Old_x;
                }

                if (Can_place_block(Grid, Rotated_cells,
                    Block_cell_counts[Falling_piece], Falling_x, Falling_y)) {

                    for (int Cell = 0; Cell < Block_cell_counts[Falling_piece]; Cell++) {
                        Active_cells[Cell][0] = Rotated_cells[Cell][0];
                        Active_cells[Cell][1] = Rotated_cells[Cell][1];
                    }

                    Active_width = New_width;
                    Active_height = New_height;
                }
            }
            
            //Down Arrow
            float Current_fall_interval = IsKeyDown(KEY_DOWN) ? 0.05f : Block_fall_interval;
            
            Block_fall_timer += Delta_time;

            while (Block_fall_timer >= Block_fall_interval && !Game_over) {

                Block_fall_timer -= Current_fall_interval;

                if (Can_place_block(Grid, Active_cells, Block_cell_counts[Falling_piece], Falling_x, Falling_y + 1)) {
                    Falling_y++;
                }
                else {
                    Place_block(Grid, Active_cells, Block_cell_counts[Falling_piece], Falling_x, Falling_y, Falling_piece + 1);
                    Clear_full_rows(Grid);

                    // Check if newly locked block buried the character
                    if (Check_grid_collision(Hitbox, Grid, Grid_x, Grid_y, Cell_size, 0)){
                        Game_over = 1;
                    }

                    Falling_piece = Next_piece;
                    Next_piece = GetRandomValue(0, 7);
                    
                    Active_width = Block_widths[Falling_piece];
                    Active_height = Block_heights[Falling_piece];

                    for (int Cell = 0; Cell < Block_cell_counts[Falling_piece]; Cell++) {
                        Active_cells[Cell][0] = Block_cells[Falling_piece][Cell * 2];
                        Active_cells[Cell][1] = Block_cells[Falling_piece][Cell * 2 + 1];
                    }
                    
                    Falling_x = (Columns - Active_width) / 2;
                    Falling_y = 0;
                    if (!Can_place_block(Grid, Active_cells, Block_cell_counts[Falling_piece], Falling_x, Falling_y)) {
                        Game_over = 1;
                    }
                    
                    Block_fall_timer = 0.0f;
                    break;
                }
            }
        }

        // Grid boundaries
        float Min_x = Grid_x;
        float Max_x = Grid_x + (Columns * Cell_size) - Hitbox.width;

        if (Hitbox.x < Min_x) Hitbox.x = Min_x;
        if (Hitbox.x > Max_x) Hitbox.x = Max_x;
        //dash movement
        if (IsKeyPressed(KEY_A) && !Is_dashing)
            {
                Facing_right = 0;
                Dash_start_x = Hitbox.x;
                Dash_target_x = Hitbox.x - Cell_size;
                if (Dash_target_x < Min_x) Dash_target_x = Min_x;

                Is_dashing = 1;
                Dash_timer = 0.0f;
                Dash_frame = 0;
                if (Velocity_y > 0.0f) Velocity_y *= 0.80f;
            }

        if (IsKeyPressed(KEY_D) && !Is_dashing)
            {
                Facing_right = 1;
                Dash_start_x = Hitbox.x;
                Dash_target_x = Hitbox.x + Cell_size;
                if (Dash_target_x > Max_x) Dash_target_x = Max_x;

                Is_dashing = 1;
                Dash_timer = 0.0f;
                Dash_frame = 0;
                if (Velocity_y > 0.0f) Velocity_y *= 0.80f;
            }

        // Jump
        if (IsKeyPressed(KEY_W) && On_ground) {
            Velocity_y = Jump_force;
            On_ground = 0;
        }

        float Current_gravity = Is_dashing ? (Gravity * 0.8f) : Gravity;
        Velocity_y += Current_gravity * Delta_time;
        Hitbox.y += Velocity_y * Delta_time;
        On_ground = 0;

        //Vertical block collision (landing & bumping)
        Rectangle Vertical_block;
        if (Check_grid_collision(Hitbox, Grid, Grid_x, Grid_y, Cell_size, &Vertical_block))
        {
            if (Velocity_y > 0) // falling onto top of block
            {
                Hitbox.y = Vertical_block.y - Hitbox.height;
                Velocity_y = 0;
                On_ground = 1;
            }
            else if (Velocity_y < 0)
            {
                Hitbox.y = Vertical_block.y + Vertical_block.height;
                Velocity_y = 0;
            }
        }

        // ground collision
        float Ground_y = Grid_y + (Rows * Cell_size) - Hitbox.height;
        if (Hitbox.y >= Ground_y)
        {
            Hitbox.y = Ground_y;
            if (Velocity_y > 0)
            {
                Velocity_y = 0;
                On_ground = 1;
            }

        }
        // Sensor when standing on a block
        Rectangle Foot_sensor = { Hitbox.x + 2.0f, Hitbox.y + Hitbox.height, Hitbox.width - 4.0f, 2.0f };
        Rectangle Ground_block;
        if (Velocity_y > 0 && Check_grid_collision(Foot_sensor, Grid, Grid_x, Grid_y, Cell_size, &Ground_block))
        {
            if (Hitbox.y + Hitbox.height <= Ground_block.y + 2.0f)
            {
                Hitbox.y = Ground_block.y - Hitbox.height;
                Velocity_y = 0;
                On_ground = 1;
            }
        }
        if (Is_dashing)
        {
            Dash_timer += Delta_time;

            
            float progress = Dash_timer / Dash_duration;
            if (progress >= 1.0f) progress = 1.0f;

            float Next_x = Dash_start_x + (Dash_target_x - Dash_start_x) * progress;
            Rectangle Next_hitbox = Hitbox;
            Next_hitbox.x = Next_x;

            Rectangle Collided_block;

            if (Check_grid_collision( Next_hitbox, Grid, Grid_x, Grid_y, Cell_size, &Collided_block))
            {
                if (Dash_target_x > Dash_start_x)
                {
                    //moving right
                    Hitbox.x = Collided_block.x - Hitbox.width;
                }
                else{
                    //moving left
                    Hitbox.x = Collided_block.x + Collided_block.width;
                }
            Is_dashing = 0;
            }
            else
            {
                Hitbox.x = Next_x;
                
                Dash_frame = (int)(Dash_timer / Dash_frame_speed);
                if (Dash_frame >= Dash_frame_count) Dash_frame = Dash_frame_count - 1;

                // Snap to exact target cell
                if (Is_dashing && Dash_timer >= Dash_duration)
                {
                    Hitbox.x = Dash_target_x;
                    Is_dashing = 0;
                }
            }
        }
        else
        {
            // Normal idle animation 
            Animation_time += Delta_time;
            if (Animation_time >= 0.1f)
            {
                Animation_time -= 0.1f;
                Character_frame = (Character_frame + 1) % Character_frame_count;
            }
        }

        BeginDrawing();

        ClearBackground(BLACK);

        // Draw grid
        for (int Row = 0; Row < Rows; Row++) {
            for (int Column = 0; Column < Columns; Column++) {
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

                if (Grid[Row][Column] != 0) {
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

        if (!Game_over) {
            for (int Cell = 0; Cell < Block_cell_counts[Falling_piece]; Cell++) {
                int Column = Falling_x + Active_cells[Cell][0];
                int Row = Falling_y + Active_cells[Cell][1];
                DrawRectangle(
                    Grid_x + (Column * Cell_size) + 1,
                    Grid_y + (Row * Cell_size) + 1,
                    Cell_size - 2,
                    Cell_size - 2,
                    Block_colors[Falling_piece]
                );
            }
        }

        int Preview_panel_x = Grid_x + Columns * Cell_size + 20;
        int Preview_panel_y = Grid_y;
        int Preview_cell_size = 20;
        int Preview_panel_width = 160;
        int Preview_panel_height = 180;
        int Preview_x = Preview_panel_x +
            (Preview_panel_width - Block_widths[Next_piece] * Preview_cell_size) / 2;
        int Preview_y = Preview_panel_y + 50 +
            (100 - Block_heights[Next_piece] * Preview_cell_size) / 2;

        DrawRectangle(
            Preview_panel_x,
            Preview_panel_y,
            Preview_panel_width,
            Preview_panel_height,
            DARKGRAY
        );
        DrawRectangleLines(
            Preview_panel_x,
            Preview_panel_y,
            Preview_panel_width,
            Preview_panel_height,
            GRAY
        );
        DrawText("NEXT", Preview_panel_x + 10, Preview_panel_y + 12, 20, WHITE);

        for (int Cell = 0; Cell < Block_cell_counts[Next_piece]; Cell++) {
            int Column = Block_cells[Next_piece][Cell * 2];
            int Row = Block_cells[Next_piece][Cell * 2 + 1];
            DrawRectangle(
                Preview_x + Column * Preview_cell_size,
                Preview_y + Row * Preview_cell_size,
                Preview_cell_size - 2,
                Preview_cell_size - 2,
                Block_colors[Next_piece]
            );
        }

        if (Game_over) {
            DrawText("GAME OVER", Grid_x + 45, Grid_y + 340, 24, WHITE);
        }

        Texture2D Active_texture = Is_dashing ? Dash_Character : Character;
        int Active_frame = Is_dashing ? Dash_frame : Character_frame;

        if (IsTextureValid(Active_texture))
        {
            Rectangle Source = {
                Active_frame * Frame_size,
                0,
                Facing_right ? Frame_size : -Frame_size,
                Frame_size
            };

            
            Rectangle Destination = {
                Hitbox.x + (Hitbox.width - Scaled_frame_size) / 2.0f,
                Hitbox.y + Hitbox.height - Scaled_frame_size + Bottom_padding,
                Scaled_frame_size,
                Scaled_frame_size
            };

            DrawTexturePro(
                Active_texture,
                Source,
                Destination,
                (Vector2){0, 0},
                0,
                WHITE
            );
        }
        else {
            DrawRectangleRec(Hitbox, SKYBLUE);
        }

        EndDrawing();
    }

    UnloadTexture(Character);
    UnloadTexture(Dash_Character);

    CloseWindow();

    return 0;
}

int Can_place_block(int Grid[20][10], int Cells[5][2], int Cell_count, int Piece_x, int Piece_y) {
    for (int Cell = 0; Cell < Cell_count; Cell++) {
        int X = Piece_x + Cells[Cell][0];
        int Y = Piece_y + Cells[Cell][1];
        if (X < 0 || X >= 10 || Y < 0 || Y >= 20 || Grid[Y][X] != 0) {
            return 0;
        }
    }

    return 1;
}

void Place_block(int Grid[20][10], int Cells[5][2], int Cell_count, int Piece_x, int Piece_y, int Piece_color) {
    for (int Cell = 0; Cell < Cell_count; Cell++) {
        int X = Piece_x + Cells[Cell][0];
        int Y = Piece_y + Cells[Cell][1];
        Grid[Y][X] = Piece_color;
    }
}

void Clear_full_rows(int Grid[20][10]) {
    for (int Row = 19; Row >= 0; Row--) {
        int Is_full = 1;
        for (int Column = 0; Column < 10; Column++) {
            if (Grid[Row][Column] == 0) {
                Is_full = 0;
                break;
            }
        }

        if (Is_full) {
            for (int Move_row = Row; Move_row > 0; Move_row--) {
                for (int Column = 0; Column < 10; Column++) {
                    Grid[Move_row][Column] = Grid[Move_row - 1][Column];
                }
            }
            for (int Column = 0; Column < 10; Column++) {
                Grid[0][Column] = 0;
            }
            Row++;
        }
    }
}

Texture2D LoadSprite(const char relativePath[]) // sprite loading function
{
    Texture2D tex = LoadTexture(
        TextFormat("%s%s", GetApplicationDirectory(), relativePath)
    );

    if (!IsTextureValid(tex))
    {
        tex = LoadTexture(relativePath);
    }

    if (!IsTextureValid(tex))
    {
        TraceLog(LOG_ERROR, "Sprite not found. Tried: %s%s", GetApplicationDirectory(), relativePath);
    }
    return tex;
}
int Check_grid_collision(Rectangle Hitbox, int Grid[20][10], int Grid_x, int Grid_y, int Cell_size, Rectangle *Collided_block)
{
    const float inset = 2.0f;
    int left_col = (int)((Hitbox.x + inset - Grid_x) / Cell_size);
    int right_col = (int)((Hitbox.x + Hitbox.width - inset - Grid_x) / Cell_size);
    int top_row = (int)((Hitbox.y + inset - Grid_y) / Cell_size);
    int bottom_row = (int)((Hitbox.y + Hitbox.height - inset - Grid_y) / Cell_size);
    
    for(int r = top_row; r <= bottom_row; r++){
        for(int c = left_col; c <= right_col; c++){
            if(r >= 0 && r < 20 && c >= 0 && c < 10){
                if(Grid[r][c] !=0){
                    if (Collided_block != 0) {
                        Collided_block->x = Grid_x + c * Cell_size;
                        Collided_block->y = Grid_y + r * Cell_size;
                        Collided_block->width = Cell_size;
                        Collided_block->height = Cell_size;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
