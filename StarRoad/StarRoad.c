#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include <raylib.h>

#define TILE_SIZE       40
#define MAP_SIZE        10
#define FOV             60
#define RAY_STEP        0.01f
#define PLAYER_SIZE     0.5f
#define MAX_RAY_STEPS   2500

const uint8_t map[MAP_SIZE][MAP_SIZE] = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 1, 0, 1, 1, 0, 0, 0, 1 },
    { 1, 1, 1, 0, 1, 0, 0, 0, 0, 1 },
    { 1, 0, 1, 0, 1, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 1, 0, 0, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
};

// --------------------------------------------------
// Collision detection
// --------------------------------------------------

bool IsHit(Vector2 point, float size)
{
    for (int row = 0; row < MAP_SIZE; row++) {
        for (int col = 0; col < MAP_SIZE; col++) {

            if (map[row][col] == 1) {

                if (col < point.x + size &&
                    col + 1 > point.x &&
                    row < point.y + size &&
                    row + 1 > point.y)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

// --------------------------------------------------
// Check whether a map position contains a wall
// --------------------------------------------------

bool IsWallAt(Vector2 point)
{
    int x = (int)floorf(point.x);
    int y = (int)floorf(point.y);

    if (x < 0 || x >= MAP_SIZE ||
        y < 0 || y >= MAP_SIZE) {
        return true;
    }

    return map[y][x] == 1;
}

// --------------------------------------------------
// Distance
// --------------------------------------------------

float Dist(Vector2 v1, Vector2 v2)
{
    float dx = v1.x - v2.x;
    float dy = v1.y - v2.y;

    return sqrtf(dx * dx + dy * dy);
}

// --------------------------------------------------
// Raycasting
// --------------------------------------------------

void StepRay(
    Vector2 position,
    Vector2 forward,
    Vector2 *pHit,
    float *wallX,
    int *hitSide
)
{
    Vector2 current = position;

    for (int i = 0; i < MAX_RAY_STEPS; i++) {

        Vector2 next = {
            current.x + forward.x * RAY_STEP,
            current.y + forward.y * RAY_STEP
        };

        if (IsWallAt(next)) {

            *pHit = next;

            if ((int)floorf(current.x) !=
                (int)floorf(next.x)) {

                *wallX = next.y - floorf(next.y);
                *hitSide = 0;

            } else {

                *wallX = next.x - floorf(next.x);
                *hitSide = 1;
            }

            return;
        }

        current = next;
    }

    *pHit = current;
    *wallX = 0.0f;
    *hitSide = 0;
}

// --------------------------------------------------
// 3D rendering with textures
// --------------------------------------------------

void Render3DMap(
    Vector2 cameraPosition,
    float cameraRotation,
    int lineThickness,
    int fov,
    Texture2D wallTexture
)
{
    for (int i = -fov / 2; i < fov / 2; i++) {

        Vector2 hit = cameraPosition;

        float wallX = 0.0f;
        int hitSide = 0;

        float angle =
            (cameraRotation + i) * (PI / 180.0f);

        Vector2 dir = {
            sinf(angle),
            cosf(angle)
        };

        StepRay(
            cameraPosition,
            dir,
            &hit,
            &wallX,
            &hitSide
        );

        // Distance to wall
        float dist = Dist(cameraPosition, hit);

        // Fish-eye correction
        dist *= cosf(i * PI / 180.0f);

        if (dist < 0.001f) {
            dist = 0.001f;
        }

        // Projected wall height
        float wallHeight = 1000.0f / dist;

        int screenX =
            i * lineThickness +
            lineThickness * fov / 2 +
            10 * TILE_SIZE;

        int screenY =
            5 * TILE_SIZE - (int)(wallHeight / 2);

        // Texture coordinate
        int textureX =
            (int)(wallX * wallTexture.width);

        if (textureX < 0) {
            textureX = 0;
        }

        if (textureX >= wallTexture.width) {
            textureX = wallTexture.width - 1;
        }

        // Flip texture on some wall faces
        if ((hitSide == 0 && dir.x > 0) ||
            (hitSide == 1 && dir.y < 0)) {

            textureX =
                wallTexture.width - textureX - 1;
        }

        Rectangle source = {
            (float)textureX,
            0.0f,
            1.0f,
            (float)wallTexture.height
        };

        Rectangle destination = {
            (float)screenX,
            (float)screenY,
            (float)lineThickness,
            wallHeight
        };

        // Basic distance shading
        int brightness = 255 - (int)(dist * 25.0f);

        if (hitSide == 1) {
            brightness *= 0.75f;
        }

        if (brightness < 0) brightness = 0;
        if (brightness > 255) brightness = 255;

        Color tint = {
            (unsigned char)brightness,
            (unsigned char)brightness,
            (unsigned char)brightness,
            255
        };

        DrawTexturePro(
            wallTexture,
            source,
            destination,
            (Vector2){ 0.0f, 0.0f },
            0.0f,
            tint
        );
    }
}

// --------------------------------------------------
// 2D map rendering
// --------------------------------------------------

void Render2DMap(void)
{
    for (int row = 0; row < MAP_SIZE; row++) {
        for (int col = 0; col < MAP_SIZE; col++) {

            Color color = BLACK;

            if (map[row][col] == 1) {
                color = BROWN;
            }

            DrawRectangle(
                col * TILE_SIZE,
                row * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE,
                color
            );

            DrawRectangleLines(
                col * TILE_SIZE,
                row * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE,
                DARKGRAY
            );
        }
    }
}

// --------------------------------------------------
// Player rendering
// --------------------------------------------------

void Render2DPlayer(Vector2 position)
{
    DrawCircle(
        (int)(position.x * TILE_SIZE + TILE_SIZE / 2),
        (int)(position.y * TILE_SIZE + TILE_SIZE / 2),
        6,
        ORANGE
    );
}

// --------------------------------------------------
// Player update
// --------------------------------------------------

Vector2 Update2DPlayer(
    Vector2 *position,
    float *rotation
)
{
    float deltaTime = GetFrameTime();

    Vector2 forward = {
        sinf(*rotation * PI / 180.0f),
        cosf(*rotation * PI / 180.0f)
    };

    Vector2 velocity = { 0.0f, 0.0f };

    float moveSpeed = 2.0f * deltaTime;
    float rotateSpeed = 120.0f * deltaTime;

    if (IsKeyDown(KEY_W)) {
        velocity.x += forward.x * moveSpeed;
        velocity.y += forward.y * moveSpeed;
    }

    if (IsKeyDown(KEY_S)) {
        velocity.x -= forward.x * moveSpeed;
        velocity.y -= forward.y * moveSpeed;
    }

    if (IsKeyDown(KEY_A)) {
        *rotation -= rotateSpeed;
    }

    if (IsKeyDown(KEY_D)) {
        *rotation += rotateSpeed;
    }

    // Horizontal collision
    Vector2 nextX = {
        position->x + velocity.x,
        position->y
    };

    if (!IsHit(nextX, PLAYER_SIZE)) {
        position->x = nextX.x;
    }

    // Vertical collision
    Vector2 nextY = {
        position->x,
        position->y + velocity.y
    };

    if (!IsHit(nextY, PLAYER_SIZE)) {
        position->y = nextY.y;
    }

    forward.x = sinf(*rotation * PI / 180.0f);
    forward.y = cosf(*rotation * PI / 180.0f);

    return forward;
}

// --------------------------------------------------
// Main
// --------------------------------------------------

int main(void)
{
    int lineWidth = 10;

    int windowWidth =
        (MAP_SIZE * TILE_SIZE) + (lineWidth * FOV);

    int windowHeight = MAP_SIZE * TILE_SIZE;

    InitWindow(
        windowWidth,
        windowHeight,
        "Textured Raycasting - Raylib"
    );

    // Load wall texture
    Texture2D wallTexture = LoadTexture("wall.png");

    if (wallTexture.id == 0) {
        TraceLog(
            LOG_ERROR,
            "Could not load wall.png"
        );

        CloseWindow();
        return 1;
    }

    SetTextureFilter(
        wallTexture,
        TEXTURE_FILTER_POINT
    );

    SetTargetFPS(60);

    Vector2 playerPosition = { 1.0f, 1.0f };

    float playerRotation = 0.0f;

    while (!WindowShouldClose()) {

        Update2DPlayer(
            &playerPosition,
            &playerRotation
        );

        BeginDrawing();

        ClearBackground(BLACK);

        // 2D view
        Render2DMap();

        Render2DPlayer(playerPosition);

        // 3D view
        Render3DMap(
            playerPosition,
            playerRotation,
            lineWidth,
            FOV,
            wallTexture
        );

        EndDrawing();
    }

    UnloadTexture(wallTexture);

    CloseWindow();

    return 0;
}
