/*******************************************************************************************
*
*   raylib [core] example - basic window
*
*   Example complexity rating: [★☆☆☆] 1/4
*
*   Welcome to raylib!
*
*   To test examples, just press F6 and execute 'raylib_compile_execute' script
*   Note that compiled executable is placed in the same folder as .c file
*
*   To test the examples on Web, press F6 and execute 'raylib_compile_execute_web' script
*   Web version of the program is generated in the same folder as .c file
*
*   You can find all basic examples on C:\raylib\raylib\examples folder or
*   raylib official webpage: www.raylib.com
*
*   Enjoy using raylib. :)
*
*   Example originally created with raylib 1.0, last time updated with raylib 1.0
*
*   Example licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*
*   Copyright (c) 2013-2026 Ramon Santamaria (@raysan5)
*
********************************************************************************************/



#include "raylib.h"
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define BOARD_SIZE 8
#define TILE_SIZE 42
#define TILE_TYPES 5
#define SCORE_FONT_SIZE 20
#define MAX_SCORE_POPUPS 20

const char tile_chars[TILE_TYPES] = {'#', '@', '$', '%', '&'};

char board[BOARD_SIZE][BOARD_SIZE];
bool matched[BOARD_SIZE][BOARD_SIZE] = { 0 };
float fall_offset[BOARD_SIZE][BOARD_SIZE] = { 0 };

int score = 0;
Vector2 grid_origin;
//Texture2D background;
//Font score_font;
Vector2 selected_tile = {-1, -1};
float fall_speed = 5.0f;
float match_delay_timer = 0.0f;
const float MATCH_DELAY_DURATION = 0.2f;

float score_scale = 1.0f;
float score_scale_velocity = 0.0f;
bool score_animating = false;

typedef enum {
    STATE_IDLE,
    STATE_ANIMATING,
    STATE_MATCH_DELAY
} TileState;

TileState tile_state;

typedef struct {
    Vector2 position;
    int amount;
    float lifetime;
    float alpha;
    bool active;
} ScorePopup;

ScorePopup score_popups[MAX_SCORE_POPUPS] = {0};

char random_tile() {
    return tile_chars[rand() % TILE_TYPES];
}

void swap_tiles(int x1, int y1, int x2, int y2) {
    char temp = board[y1][x1];
    board[y1][x1] = board[y2][x2];
    board[y2][x2] = temp;    
}

bool are_tiles_adjacent(Vector2 a, Vector2 b) {
    return (abs((int)a.x - (int)b.x) + abs((int)a.y - (int)b.y)) == 1;
}

void add_score_popup(int x, int y, int amount) {//find empty entry
    for (int i = 0; i < MAX_SCORE_POPUPS; ++i) {
        if (!score_popups[i].active) {
            score_popups[i].position = (Vector2) {
                grid_origin.x + x * TILE_SIZE + TILE_SIZE / 2,
                grid_origin.y + y * TILE_SIZE + TILE_SIZE / 2
            };
            score_popups[i].amount = amount;
            score_popups[i].lifetime = 1.0f;
            score_popups[i].alpha = 1.0f;
            score_popups[i].active = true;
            break;
        }          
    }
}

bool find_matches(){
    bool found = false;
    for (int y = 0; y < BOARD_SIZE; ++y) {
        for (int x = 0; x < BOARD_SIZE; ++x) {
            matched[y][x] = false;
        }
    }
    
    for (int y = 0; y < BOARD_SIZE; ++y) {
        for (int x = 0; x < BOARD_SIZE - 2; ++x) {
            char t = board[y][x];
            if (t == board[y][x + 1] &&
                t == board[y][x + 2]) {
                matched[y][x] = matched[y][x + 1] = matched[y][x + 2] = true;//matched!
                // update score
                score += 10;
                found = true;
                score_animating = true;
                score_scale = 2.0f;
                score_scale_velocity = -2.5f;
                
                add_score_popup(x, y, 10);
                
            }
        }
    }
    
    for (int y = 0; y < BOARD_SIZE - 2; ++y) {
        for (int x = 0; x < BOARD_SIZE; ++x) {
            char t = board[y][x];
            if (t == board[y + 1][x] &&
                t == board[y + 2][x]) {
                matched[y][x] = matched[y + 1][x] = matched[y+2][x] = true;//matched!
                // update score
                score += 10;
                found = true;
                score_animating = true;
                score_scale = 2.0f;
                score_scale_velocity = -2.5f;
                
                add_score_popup(x, y, 10);
            }
        }
    }
    return found;
}

void resolve_matches() {
    for (int y = 0; y < BOARD_SIZE; ++y) {
        int write_x = BOARD_SIZE - 1;
        for (int x = BOARD_SIZE -1; x >= 0; --x) {
            if (!matched[y][x]) {
                if (x != write_x) {
                    board[y][write_x] = board[y][x];
                    fall_offset[y][write_x] = (write_x - x) * TILE_SIZE;
                    board[y][x] = ' ';
                }
                --write_x;
            }
        }
        // tiles refill
        while (write_x >= 0) {
             board[y][write_x] = random_tile();
             fall_offset[y][write_x] = (write_x + 1) * TILE_SIZE;
             --write_x;
        }
    }
    
    tile_state = STATE_ANIMATING;
}

void init_board() {
    for (int y = 0; y < BOARD_SIZE; ++y) {
        for (int x = 0; x < BOARD_SIZE; ++x) {
            board[y][x] = random_tile();
        }
    }
    int grid_width = BOARD_SIZE * TILE_SIZE;
    int grid_height = BOARD_SIZE * TILE_SIZE;
    
    grid_origin = (Vector2){
        (GetScreenWidth() - grid_width) / 2,
        (GetScreenHeight() - grid_height) / 2,       
    };
    
    if (find_matches()) {
        resolve_matches();
    }
    else {
        tile_state = STATE_IDLE;
    }
}


//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Gamuuu!");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    srand(time(NULL));
    
    //background = LoadTexture("");
    //score_font = LoadFontEx(", SCORE_FONT_SIZE, NULL, 0");
    
    init_board();
    Vector2 mouse = {0, 0};
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        mouse = GetMousePosition();
        if (tile_state == STATE_IDLE && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            int x = (mouse.x - grid_origin.x) / TILE_SIZE;
            int y = (mouse.y - grid_origin.y) / TILE_SIZE;
            if (x>=0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE) {
                //selected_tile = (Vector2){x, y};
                Vector2 current_tile = (Vector2){x, y}; 
                if (selected_tile.x < 0) {
                    selected_tile = current_tile;
                }
                else {
                    if(are_tiles_adjacent(selected_tile, current_tile)) { 
                        swap_tiles(selected_tile.x, selected_tile.y, current_tile.x, current_tile.y);
                        if (find_matches()) {
                            resolve_matches();
                        }  
                        else {
                            swap_tiles(selected_tile.x, selected_tile.y, current_tile.x, current_tile.y);
                        }
                    }
                    selected_tile = (Vector2) {-1, -1};
                }                   
            }                
        }
        //Animation
        if (tile_state == STATE_ANIMATING) {
            bool still_animating = false;
        
            for (int y = 0; y < BOARD_SIZE; ++y) {
                for (int x = 0; x < BOARD_SIZE; ++x) {
                    if (fall_offset[y][x] > 0) {
                        fall_offset[y][x] -= fall_speed;
                        if (fall_offset[y][x] < 0) {
                            fall_offset[y][x] = 0;
                        }
                        else {
                            still_animating = true;
                        }
                    }
                }               
            }
            if (!still_animating) {
                tile_state = STATE_MATCH_DELAY;
                match_delay_timer = MATCH_DELAY_DURATION;
            }
        }
        
        if (tile_state == STATE_MATCH_DELAY) {
            match_delay_timer -= GetFrameTime();
            if (match_delay_timer <= 0.0f) {
               if (find_matches()) {
                   resolve_matches();
               }
               else {
                   tile_state = STATE_IDLE;
               }
            }
        }
        
        // update score popups array
        for (int i = 0; i < MAX_SCORE_POPUPS; ++i){
            if (score_popups[i].active) {
                score_popups[i].lifetime -= GetFrameTime();
                score_popups[i].position.y -= 30 * GetFrameTime();
                score_popups[i].alpha = score_popups[i].lifetime;
                if (score_popups[i].lifetime <= 0.0f) {
                    score_popups[i].active = false;
                }
            }
        }
        // update the score animation
        if (score_animating) {
            score_scale += score_scale_velocity * GetFrameTime();
            if (score_scale <= 1.0f) {
                score_scale = 1.0f;
                score_animating = false;
            }
        }
        
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);
            /*
            DrawTexturePro(
                background,
                (Rectangle) {
                    0, 0, background.width, background.height
                },
                (Rectangle) {
                    0, 0, GetScreenWidth(), GetScreenHeight()
                },
                (Vector2) {0, 0};
                0.0f,
                WHITE
            );
            */
            DrawText("Hey Listen!", 350, 30, 20, LIGHTGRAY);
            
            DrawRectangle(
                grid_origin.x,
                grid_origin.y,
                BOARD_SIZE * TILE_SIZE,
                BOARD_SIZE * TILE_SIZE,
                WHITE
            );
            
            for (int y = 0; y < BOARD_SIZE; ++y) {
                for (int x = 0; x < BOARD_SIZE; ++x) {
                    Rectangle rect = {
                        grid_origin.x + (x * TILE_SIZE),
                        grid_origin.y + (y * TILE_SIZE),
                        TILE_SIZE,
                        TILE_SIZE
                    };
                    DrawRectangleLinesEx(rect, 1, LIGHTGRAY);
                    
                    
                    if (board[y][x] != ' ') {
                        DrawTextEx(
                            GetFontDefault(),
                            TextFormat("%c", board[y][x]),
                            (Vector2) { rect.x + 12 - fall_offset[y][x], rect.y + 8 },
                            20, 1, matched[y][x] ? DARKGRAY:LIGHTGRAY                        
                        );
                    }
                }
            }
            
            //draw selected tile
            if(selected_tile.x >= 0) {
                DrawRectangleLinesEx((Rectangle) {
                    grid_origin.x + (selected_tile.x * TILE_SIZE),
                    grid_origin.y + (selected_tile.y * TILE_SIZE),
                    TILE_SIZE,
                    TILE_SIZE},
                    2, DARKGRAY
                );
            }
            
        
            DrawText(TextFormat("SCORE: %d", score), 350, 400, SCORE_FONT_SIZE * score_scale, LIGHTGRAY);
            
            // draw score popups :
            for (int i = 0; i < MAX_SCORE_POPUPS; i++) {
                if (score_popups[i].active) {
                    Color c = Fade(LIGHTGRAY, score_popups[i].alpha);
                    DrawText(TextFormat("+%d", score_popups[i].amount), score_popups[i].position.x, score_popups[i].position.y, 20, c );
                }
            }

        EndDrawing();
        
    }

    // De-Initialization
   //UnloadTexture(background);
  //UnloadFont(score_font); 
  
    CloseWindow();        // Close window and OpenGL context
    

    return 0;
}










