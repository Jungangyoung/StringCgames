
#include <SDL3/SDL.h>
#include <stdbool.h>

#define TILE_SIZE 8
#define SCALE 4

#define MAP_WIDTH 19
#define MAP_HEIGHT 14

// Dungeon map
char map[MAP_HEIGHT][MAP_WIDTH + 1] = {
    "###################",
    "#.................#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#.........####....#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#.................#",
    "#.................#",
    "###################"
};

// Player position
int playerX = 6;
int playerY = 2;

// Move player if destination is walkable
void move_player(int dx, int dy)
{
    int newX = playerX + dx;
    int newY = playerY + dy;

    // Check map boundaries
    if (newX < 0 || newX >= MAP_WIDTH ||
        newY < 0 || newY >= MAP_HEIGHT)
        return;

    // Check wall collision
    if (map[newY][newX] == '#')
        return;

    playerX = newX;
    playerY = newY;
}

int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL Init Error: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "String Graphic Rogue",
        MAP_WIDTH * TILE_SIZE * SCALE,
        MAP_HEIGHT * TILE_SIZE * SCALE,
        0
    );

    if (!window)
    {
        SDL_Log("Window Error: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Software renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        "software"
    );

    if (!renderer)
    {
        SDL_Log("Renderer Error: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Log("Renderer: %s", SDL_GetRendererName(renderer));

    SDL_SetRenderScale(renderer, SCALE, SCALE);

    bool running = true;
    SDL_Event event;

    while (running)
    {
        // Input handling
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN &&
                !event.key.repeat)
            {
                switch (event.key.key)
                {
                case SDLK_UP:
                    move_player(0, -1);
                    break;

                case SDLK_DOWN:
                    move_player(0, 1);
                    break;

                case SDLK_LEFT:
                    move_player(-1, 0);
                    break;

                case SDLK_RIGHT:
                    move_player(1, 0);
                    break;

                case SDLK_ESCAPE:
                    running = false;
                    break;
                }
            }
        }

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Render dungeon
        for (int y = 0; y < MAP_HEIGHT; y++)
        {
            for (int x = 0; x < MAP_WIDTH; x++)
            {
                char character;

                // Player takes priority over map
                if (x == playerX && y == playerY)
                {
                    character = '@';
                    SDL_SetRenderDrawColor(
                        renderer, 255, 220, 0, 255
                    );
                }
                else
                {
                    character = map[y][x];

                    switch (character)
                    {
                    case '#':
                        SDL_SetRenderDrawColor(
                            renderer, 160, 160, 160, 255
                        );
                        break;

                    case '.':
                        SDL_SetRenderDrawColor(
                            renderer, 80, 80, 80, 255
                        );
                        break;

                    default:
                        continue;
                    }
                }

                char text[2] = { character, '\0' };

                SDL_RenderDebugText(
                    renderer,
                    (float)(x * TILE_SIZE),
                    (float)(y * TILE_SIZE),
                    text
                );
            }
        }

        SDL_RenderPresent(renderer);
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
