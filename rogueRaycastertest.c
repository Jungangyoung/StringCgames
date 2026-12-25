#include <SDL3/SDL.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>

// ==================================================
// CONFIGURATION
// ==================================================

#define TILE_SIZE 8
#define SCALE 8
#define WALL_TEXTURE_SIZE 1024

#define MAP_WIDTH 19
#define MAP_HEIGHT 14

#define SCREEN_WIDTH  (MAP_WIDTH * TILE_SIZE)
#define SCREEN_HEIGHT (MAP_HEIGHT * TILE_SIZE)

#define FOV 1.04719755f
#define MOVE_SPEED 3.0f
#define ROTATION_SPEED 2.0f

#define HORIZON (SCREEN_HEIGHT / 2)
#define CAMERA_HEIGHT 0.5f
#define NEAR_PLANE 0.05f

// ==================================================
// MAP
// ==================================================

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

// Original player position
float playerX = 6.0f;
float playerY = 2.0f;
float playerAngle = 0.0f;

// ==================================================
// TEXTURES
// ==================================================

SDL_Texture* wallTexture = NULL;
SDL_Texture* floorTexture = NULL;

// ==================================================
// FLOOR GEOMETRY
// ==================================================

typedef struct
{
    float cameraX;
    float depth;
    float u;
    float v;
} ClipVertex;

typedef struct
{
    float x;
    float y;
    float depth;
    float u;
    float v;
} ProjectedVertex;

typedef struct
{
    int x;
    int y;
    float distance;
} FloorTile;

// ==================================================
// TEXTURE CREATION
// ==================================================

SDL_Texture* create_glyph_texture(
    SDL_Renderer* renderer,
    char character)
{
    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_TARGET,
        TILE_SIZE,
        TILE_SIZE
    );

    if (!texture)
    {
        SDL_Log("Texture creation failed: %s", SDL_GetError());
        return NULL;
    }

    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_NONE);
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    if (!SDL_SetRenderTarget(renderer, texture))
    {
        SDL_DestroyTexture(texture);
        return NULL;
    }

    SDL_SetRenderScale(renderer, 1.0f, 1.0f);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    char text[2] = { character, '\0' };
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, 0.0f, 0.0f, text);

    SDL_SetRenderTarget(renderer, NULL);
    return texture;
}

// Create a 512x512 wall texture containing ONE very large '#'.
// The black pixels form the cube's dark surface; the white glyph is
// its visible ASCII texture. The wall raycaster maps this image onto
// each wall face using proper perspective texture coordinates.
SDL_Texture* create_wall_texture(SDL_Renderer* renderer)
{
    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_TARGET,
        WALL_TEXTURE_SIZE,
        WALL_TEXTURE_SIZE
    );

    if (!texture)
    {
        SDL_Log("Wall texture creation failed: %s", SDL_GetError());
        return NULL;
    }

    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_NONE);
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    if (!SDL_SetRenderTarget(renderer, texture))
    {
        SDL_DestroyTexture(texture);
        return NULL;
    }

    // One large, high-resolution '#' per wall-face texture.
    // The entire 1024x1024 image maps to ONE map-cell wall face.
    SDL_SetRenderScale(renderer, 1.0f, 1.0f);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 235, 235, 235, 255);

    // Bold '#' with generous margins, drawn directly at 1024x1024.
    // The two vertical bars and two crossbars form one single glyph.
    const float barWidth = 150.0f;
    const float marginX = 230.0f;
    const float marginY = 110.0f;
    const float crossbarHeight = 145.0f;
    const float crossbarY1 = 330.0f;
    const float crossbarY2 = 550.0f;

    SDL_FRect verticalLeft = {
        marginX, marginY, barWidth, WALL_TEXTURE_SIZE - 2.0f * marginY
    };
    SDL_FRect verticalRight = {
        WALL_TEXTURE_SIZE - marginX - barWidth,
        marginY, barWidth, WALL_TEXTURE_SIZE - 2.0f * marginY
    };
    SDL_FRect horizontalTop = {
        120.0f, crossbarY1,
        WALL_TEXTURE_SIZE - 240.0f, crossbarHeight
    };
    SDL_FRect horizontalBottom = {
        120.0f, crossbarY2,
        WALL_TEXTURE_SIZE - 240.0f, crossbarHeight
    };

    SDL_RenderFillRect(renderer, &verticalLeft);
    SDL_RenderFillRect(renderer, &verticalRight);
    SDL_RenderFillRect(renderer, &horizontalTop);
    SDL_RenderFillRect(renderer, &horizontalBottom);

    SDL_SetRenderTarget(renderer, NULL);
    SDL_SetRenderScale(renderer, 1.0f, 1.0f);
    return texture;
}

// ==================================================
// COLLISION
// ==================================================

bool is_wall(int x, int y)
{
    if (x < 0 || x >= MAP_WIDTH ||
        y < 0 || y >= MAP_HEIGHT)
    {
        return true;
    }

    return map[y][x] == '#';
}

void move_player(float dx, float dy)
{
    const float radius = 0.2f;

    int checkX = (int)floorf(
        playerX + dx + (dx >= 0.0f ? radius : -radius)
    );

    if (!is_wall(checkX, (int)floorf(playerY)))
    {
        playerX += dx;
    }

    int checkY = (int)floorf(
        playerY + dy + (dy >= 0.0f ? radius : -radius)
    );

    if (!is_wall((int)floorf(playerX), checkY))
    {
        playerY += dy;
    }
}

// ==================================================
// FLOOR TILE SORTING
// ==================================================

int compare_floor_tiles(const void* a, const void* b)
{
    const FloorTile* tileA = (const FloorTile*)a;
    const FloorTile* tileB = (const FloorTile*)b;

    if (tileA->distance < tileB->distance)
        return 1;

    if (tileA->distance > tileB->distance)
        return -1;

    return 0;
}

// ==================================================
// FLOOR NEAR-PLANE CLIPPING
// ==================================================

int clip_floor_polygon(
    ClipVertex input[4],
    ClipVertex output[8])
{
    int count = 0;

    for (int i = 0; i < 4; i++)
    {
        ClipVertex a = input[i];
        ClipVertex b = input[(i + 1) % 4];

        bool aInside = a.depth >= NEAR_PLANE;
        bool bInside = b.depth >= NEAR_PLANE;

        if (aInside && bInside)
        {
            output[count++] = b;
        }
        else if (aInside && !bInside)
        {
            float t =
                (NEAR_PLANE - a.depth) /
                (b.depth - a.depth);

            ClipVertex intersection;

            intersection.cameraX =
                a.cameraX + t * (b.cameraX - a.cameraX);

            intersection.depth = NEAR_PLANE;

            intersection.u =
                a.u + t * (b.u - a.u);

            intersection.v =
                a.v + t * (b.v - a.v);

            output[count++] = intersection;
        }
        else if (!aInside && bInside)
        {
            float t =
                (NEAR_PLANE - a.depth) /
                (b.depth - a.depth);

            ClipVertex intersection;

            intersection.cameraX =
                a.cameraX + t * (b.cameraX - a.cameraX);

            intersection.depth = NEAR_PLANE;

            intersection.u =
                a.u + t * (b.u - a.u);

            intersection.v =
                a.v + t * (b.v - a.v);

            output[count++] = intersection;
            output[count++] = b;
        }
    }

    return count;
}

// ==================================================
// FLOOR PROJECTION
// ==================================================

void render_floor(SDL_Renderer* renderer)
{
    float dirX = cosf(playerAngle);
    float dirY = sinf(playerAngle);

    float rightX = -dirY;
    float rightY = dirX;

    float focalLength =
        SCREEN_WIDTH / (2.0f * tanf(FOV / 2.0f));

    // Collect floor tiles and batch their geometry into one draw call.
    FloorTile tiles[MAP_WIDTH * MAP_HEIGHT];
    int tileCount = 0;

    SDL_Vertex allVertices[MAP_WIDTH * MAP_HEIGHT * 8];
    int allIndices[MAP_WIDTH * MAP_HEIGHT * 18];
    int allVertexCount = 0;
    int allIndexCount = 0;

    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (map[y][x] == '#')
                continue;

            float dx = x + 0.5f - playerX;
            float dy = y + 0.5f - playerY;

            float depth = dx * dirX + dy * dirY;

            if (depth <= 0.0f)
                continue;

            tiles[tileCount++] = (FloorTile){
                x,
                y,
                depth
            };
        }
    }

    // Draw distant tiles first
    qsort(
        tiles,
        tileCount,
        sizeof(FloorTile),
        compare_floor_tiles
    );

    // Render each map floor tile as one textured square
    for (int i = 0; i < tileCount; i++)
    {
        int tx = tiles[i].x;
        int ty = tiles[i].y;

        float worldX[4] = {
            (float)tx,
            (float)tx + 1.0f,
            (float)tx + 1.0f,
            (float)tx
        };

        float worldY[4] = {
            (float)ty,
            (float)ty,
            (float)ty + 1.0f,
            (float)ty + 1.0f
        };

        ClipVertex input[4];

        input[0] = (ClipVertex){ 0 };
        input[1] = (ClipVertex){ 0 };
        input[2] = (ClipVertex){ 0 };
        input[3] = (ClipVertex){ 0 };

        for (int j = 0; j < 4; j++)
        {
            float dx = worldX[j] - playerX;
            float dy = worldY[j] - playerY;

            input[j].cameraX =
                dx * rightX + dy * rightY;

            input[j].depth =
                dx * dirX + dy * dirY;
        }

        input[0].u = 0.0f;
        input[0].v = 0.0f;

        input[1].u = 1.0f;
        input[1].v = 0.0f;

        input[2].u = 1.0f;
        input[2].v = 1.0f;

        input[3].u = 0.0f;
        input[3].v = 1.0f;

        ClipVertex clipped[8];

        int count = clip_floor_polygon(input, clipped);

        if (count < 3)
            continue;

        SDL_Vertex vertices[8];

        float brightness =
            220.0f / (1.0f + tiles[i].distance * 0.15f);

        if (brightness < 25.0f)
            brightness = 25.0f;

        if (brightness > 220.0f)
            brightness = 220.0f;

        for (int j = 0; j < count; j++)
        {
            float depth = clipped[j].depth;

            float screenX =
                SCREEN_WIDTH / 2.0f +
                focalLength * clipped[j].cameraX / depth;

            float screenY =
                HORIZON +
                focalLength * CAMERA_HEIGHT / depth;

            vertices[j].position.x = screenX;
            vertices[j].position.y = screenY;

            vertices[j].tex_coord.x = clipped[j].u;
            vertices[j].tex_coord.y = clipped[j].v;

            vertices[j].color = (SDL_FColor){
                brightness / 255.0f,
                brightness / 255.0f,
                brightness / 255.0f,
                1.0f
            };
        }

        int indices[18];

        int indexCount = 0;

        // Triangulate the projected polygon
        for (int j = 1; j < count - 1; j++)
        {
            indices[indexCount++] = 0;
            indices[indexCount++] = j;
            indices[indexCount++] = j + 1;
        }

        // Append this tile's polygon to the shared geometry batch.
        const int baseVertex = allVertexCount;

        for (int j = 0; j < count; ++j)
            allVertices[allVertexCount++] = vertices[j];

        for (int j = 0; j < indexCount; ++j)
            allIndices[allIndexCount++] = baseVertex + indices[j];
    }

    // Render all visible floor tiles in one SDL call.
    if (allVertexCount > 0)
    {
        SDL_RenderGeometry(
            renderer,
            floorTexture,
            allVertices,
            allVertexCount,
            allIndices,
            allIndexCount
        );
    }
}

// ==================================================
// WALL RAYCASTER
// ==================================================

void render_walls(SDL_Renderer* renderer)
{
    const float dirX = cosf(playerAngle);
    const float dirY = sinf(playerAngle);

    const float planeX = -dirY * tanf(FOV / 2.0f);
    const float planeY = dirX * tanf(FOV / 2.0f);

    const float focalLength =
        SCREEN_WIDTH / (2.0f * tanf(FOV / 2.0f));

    /*
       The logical framebuffer is 152 pixels wide and is enlarged 8x.
       152 rays are therefore sufficient: one ray per logical pixel.
       Crucially, all wall slices are submitted in ONE geometry call,
       instead of 1,216 individual SDL_RenderTexture calls.
    */
    SDL_Vertex vertices[SCREEN_WIDTH * 4];
    int indices[SCREEN_WIDTH * 6];
    int vertexCount = 0;
    int indexCount = 0;

    for (int x = 0; x < SCREEN_WIDTH; ++x)
    {
        const float cameraX =
            2.0f * ((float)x + 0.5f) / (float)SCREEN_WIDTH - 1.0f;

        const float rayDirX = dirX + planeX * cameraX;
        const float rayDirY = dirY + planeY * cameraX;

        int mapX = (int)floorf(playerX);
        int mapY = (int)floorf(playerY);

        const float deltaDistX = fabsf(rayDirX) < 0.000001f
            ? 1e30f : fabsf(1.0f / rayDirX);
        const float deltaDistY = fabsf(rayDirY) < 0.000001f
            ? 1e30f : fabsf(1.0f / rayDirY);

        float sideDistX;
        float sideDistY;
        int stepX;
        int stepY;

        if (rayDirX < 0.0f)
        {
            stepX = -1;
            sideDistX = (playerX - (float)mapX) * deltaDistX;
        }
        else
        {
            stepX = 1;
            sideDistX = ((float)mapX + 1.0f - playerX) * deltaDistX;
        }

        if (rayDirY < 0.0f)
        {
            stepY = -1;
            sideDistY = (playerY - (float)mapY) * deltaDistY;
        }
        else
        {
            stepY = 1;
            sideDistY = ((float)mapY + 1.0f - playerY) * deltaDistY;
        }

        int hit = 0;
        int side = 0;

        while (!hit)
        {
            if (sideDistX < sideDistY)
            {
                sideDistX += deltaDistX;
                mapX += stepX;
                side = 0;
            }
            else
            {
                sideDistY += deltaDistY;
                mapY += stepY;
                side = 1;
            }

            if (is_wall(mapX, mapY))
                hit = 1;
        }

        float distance = (side == 0)
            ? sideDistX - deltaDistX
            : sideDistY - deltaDistY;

        if (distance < 0.01f)
            distance = 0.01f;

        const float wallHeight = focalLength / distance;
        const float wallStart = HORIZON - wallHeight * 0.5f;
        const float wallEnd = HORIZON + wallHeight * 0.5f;

        const float yTop = fmaxf(0.0f, wallStart);
        const float yBottom = fminf((float)SCREEN_HEIGHT, wallEnd);

        if (yBottom <= yTop)
            continue;

        float wallU = (side == 0)
            ? playerY + distance * rayDirY
            : playerX + distance * rayDirX;
        wallU -= floorf(wallU);

        int textureX = (int)(wallU * (float)WALL_TEXTURE_SIZE);
        if (textureX < 0) textureX = 0;
        if (textureX >= WALL_TEXTURE_SIZE)
            textureX = WALL_TEXTURE_SIZE - 1;

        const float vTop =
            (yTop - wallStart) / wallHeight;
        const float vBottom =
            (yBottom - wallStart) / wallHeight;

        float brightness = 1.0f / (1.0f + distance * 0.2f);
        if (side == 1)
            brightness *= 0.7f;
        if (brightness < 0.08f)
            brightness = 0.08f;
        if (brightness > 1.0f)
            brightness = 1.0f;

        const float u0 = (float)textureX / (float)WALL_TEXTURE_SIZE;
        const float u1 = (float)(textureX + 1) / (float)WALL_TEXTURE_SIZE;

        const int base = vertexCount;

        // A single one-pixel-wide vertical wall slice.
        vertices[vertexCount++] = (SDL_Vertex){
            { (float)x, yTop },
            { brightness, brightness, brightness, 1.0f },
            { u0, vTop }
        };
        vertices[vertexCount++] = (SDL_Vertex){
            { (float)(x + 1), yTop },
            { brightness, brightness, brightness, 1.0f },
            { u1, vTop }
        };
        vertices[vertexCount++] = (SDL_Vertex){
            { (float)(x + 1), yBottom },
            { brightness, brightness, brightness, 1.0f },
            { u1, vBottom }
        };
        vertices[vertexCount++] = (SDL_Vertex){
            { (float)x, yBottom },
            { brightness, brightness, brightness, 1.0f },
            { u0, vBottom }
        };

        indices[indexCount++] = base;
        indices[indexCount++] = base + 1;
        indices[indexCount++] = base + 2;
        indices[indexCount++] = base;
        indices[indexCount++] = base + 2;
        indices[indexCount++] = base + 3;
    }

    if (vertexCount > 0)
    {
        SDL_RenderGeometry(
            renderer,
            wallTexture,
            vertices,
            vertexCount,
            indices,
            indexCount
        );
    }
}

// ==================================================
// MAIN
// ==================================================

int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL initialization failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "3D ASCII Texture Raycaster",
        SCREEN_WIDTH * SCALE,
        SCREEN_HEIGHT * SCALE,
        0
    );

    if (!window)
    {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer =
        SDL_CreateRenderer(window, "software");

    if (!renderer)
    {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());

        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Floor keeps its original small 8x8 dot texture.
    floorTexture = create_glyph_texture(renderer, '.');

    // Walls use one large 1024x1024 '#' per map-cell face.
    wallTexture = create_wall_texture(renderer);

    // Enlarge the completed logical image 8 times for display.
    SDL_SetRenderScale(renderer, SCALE, SCALE);

    if (!wallTexture || !floorTexture)
    {
        SDL_Log("Glyph texture creation failed.");

        if (wallTexture)
            SDL_DestroyTexture(wallTexture);

        if (floorTexture)
            SDL_DestroyTexture(floorTexture);

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();

        return 1;
    }

    bool running = true;
    SDL_Event event;

    Uint64 previousTime = SDL_GetTicks();

    while (running)
    {
        // Delta time
        Uint64 currentTime = SDL_GetTicks();

        float deltaTime =
            (currentTime - previousTime) / 1000.0f;

        previousTime = currentTime;

        if (deltaTime > 0.05f)
            deltaTime = 0.05f;

        // Events
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.key == SDLK_ESCAPE)
            {
                running = false;
            }
        }

        // Input
        const bool* keys = SDL_GetKeyboardState(NULL);

        float move = MOVE_SPEED * deltaTime;
        float rotate = ROTATION_SPEED * deltaTime;

        if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])
        {
            move_player(
                cosf(playerAngle) * move,
                sinf(playerAngle) * move
            );
        }

        if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])
        {
            move_player(
                -cosf(playerAngle) * move,
                -sinf(playerAngle) * move
            );
        }

        if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])
            playerAngle -= rotate;

        if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT])
            playerAngle += rotate;

        // Render
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Floor first, walls afterwards
        render_floor(renderer);
        render_walls(renderer);

        SDL_RenderPresent(renderer);
    }

    // Cleanup
    SDL_DestroyTexture(wallTexture);
    SDL_DestroyTexture(floorTexture);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
