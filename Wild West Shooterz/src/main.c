#include <math.h>

#include "raylib.h"

#define PLAYER_SPEED 5.0f
#define ENEMY_SPEED 2.5f

void settingTheGameIcon();
void updateEnemyMovement(Vector2 *enemyPosition, Vector2 cowboyPosition);
void updatePlayerMovement(Vector2 *cowboyPosition, float cowboyWidth,
                          float cowboyHeight);

int main(void)
{
    InitWindow(GetScreenWidth(), GetScreenHeight(), "Wild West Shooterz");
    ToggleFullscreen();
    settingTheGameIcon();
    SetTargetFPS(120);

    Texture2D enemy = LoadTexture("images/enemy.png");
    Vector2 enemyPosition = {GetRandomValue(-50, 0), GetRandomValue(-50, 0)};

    float enemyWidth = enemy.width * 0.3f;
    float enemyHeight = enemy.height * 0.3f;

    Rectangle enemySource = {0, 0, enemy.width, enemy.height};
    Vector2 enemyOrigin = {enemyWidth / 2, enemyHeight / 2};

    Texture2D cowboyPlayer = LoadTexture("images/cowboy.png");
    float cowboyWidth = cowboyPlayer.width * 0.2f;
    float cowboyHeight = cowboyPlayer.height * 0.2f;

    Vector2 cowboyPosition = {GetScreenWidth() / 2.0f - cowboyWidth / 2,
                              GetScreenHeight() / 2.0f - cowboyHeight / 2};

    Rectangle playerSource = {0, 0, cowboyPlayer.width, cowboyPlayer.height};
    Vector2 playerOrigin = {cowboyWidth / 2, cowboyHeight / 2};

    Texture2D background = LoadTexture("images/background.png");

    while (!WindowShouldClose())
    {
        updatePlayerMovement(&cowboyPosition, cowboyWidth, cowboyHeight);
        updateEnemyMovement(&enemyPosition, cowboyPosition);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawTextureEx(background, (Vector2){0, 0}, 0.0f, 0.3f, WHITE);

        Vector2 mouse = {GetMouseX(), GetMouseY()};
        Vector2 playerToMouse = {mouse.x - cowboyPosition.x,
                                 mouse.y - cowboyPosition.y};
        float playerRotation =
            atan2(playerToMouse.y, playerToMouse.x) * RAD2DEG;

        Rectangle playerDest = {cowboyPosition.x, cowboyPosition.y, cowboyWidth,
                                cowboyHeight};

        DrawTexturePro(cowboyPlayer, playerSource, playerDest, playerOrigin,
                       playerRotation, WHITE);

        Vector2 enemyToPlayer = {cowboyPosition.x - enemyPosition.x,
                                 cowboyPosition.y - enemyPosition.y};
        float enemyRotation = atan2(enemyToPlayer.y, enemyToPlayer.x) * RAD2DEG;

        Rectangle enemyDest = {enemyPosition.x, enemyPosition.y, enemyWidth,
                               enemyHeight};

        DrawTexturePro(enemy, enemySource, enemyDest, enemyOrigin,
                       enemyRotation, WHITE);

        EndDrawing();
    }

    UnloadTexture(background);
    UnloadTexture(cowboyPlayer);
    UnloadTexture(enemy);
    CloseWindow();

    return 0;
}

void settingTheGameIcon()
{
    Image logo = LoadImage("images/logo.png");
    SetWindowIcon(logo);
    UnloadImage(logo);
}

void updatePlayerMovement(Vector2 *cowboyPosition, float cowboyWidth,
                          float cowboyHeight)
{
    Vector2 axis = {0};

    if (IsKeyDown(KEY_W) && cowboyPosition->y - cowboyHeight / 2 > 0)
        axis.y -= PLAYER_SPEED;
    if (IsKeyDown(KEY_S) &&
        cowboyPosition->y + cowboyHeight / 2 < GetScreenHeight())
        axis.y += PLAYER_SPEED;
    if (IsKeyDown(KEY_A) && cowboyPosition->x - cowboyWidth / 2 > 0)
        axis.x -= PLAYER_SPEED;
    if (IsKeyDown(KEY_D) &&
        cowboyPosition->x + cowboyWidth / 2 < GetScreenWidth())
        axis.x += PLAYER_SPEED;

    if (axis.x != 0 && axis.y != 0)
    {
        axis.x /= sqrtf(2.0f);
        axis.y /= sqrtf(2.0f);
    }

    cowboyPosition->x += axis.x;
    cowboyPosition->y += axis.y;
}

void updateEnemyMovement(Vector2 *enemyPosition, Vector2 playerPosition)
{
    Vector2 direction = {playerPosition.x - enemyPosition->x,
                         playerPosition.y - enemyPosition->y};

    float length = sqrtf(direction.x * direction.x + direction.y * direction.y);

    if (length > 0.0f)
    {
        direction.x /= length;
        direction.y /= length;

        enemyPosition->x += direction.x * ENEMY_SPEED;
        enemyPosition->y += direction.y * ENEMY_SPEED;
    }
}
