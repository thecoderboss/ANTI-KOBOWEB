#include "raylib.h"
#include <emscripten/emscripten.h>

struct Obstacle { float z; int lane, type; bool active; }; // type: 0=spike, 1=tall block, 2=ceiling spike
Camera3D cam = { {0.0f, 3.6f, 7.5f}, {0.0f, 1.0f, -2.0f}, {0.0f, 1.0f, 0.0f}, 48.0f, CAMERA_PERSPECTIVE };
Obstacle obs[18];
int lane = 0, score = 0, best = 0;
float curX = 0.0f, cubeY = 0.5f, velY = 0.0f, spin = 0.0f, speed = 0.34f, spawnTimer = 0.0f;
bool dead = false;

void SpawnWave() {
    int safeLane = GetRandomValue(-1, 1);
    int mode = GetRandomValue(0, 3); // 0=wall of spikes w/ 1 gap, 1=double spike, 2=ceiling trap, 3=tall monoliths
    for (int l = -1; l <= 1; l++) {
        if (l == safeLane && mode != 2) continue;
        int count = (mode == 1) ? 2 : 1;
        for (int c = 0; c < count; c++) {
            for (int i = 0; i < 18; i++) {
                if (!obs[i].active) {
                    obs[i] = { -22.0f - (c * 1.4f), l, (mode == 2 && l == safeLane) ? 2 : (mode == 3 ? 1 : 0), true };
                    break;
                }
            }
        }
    }
}

void ResetGame() {
    dead = false; score = 0; lane = 0; curX = 0.0f; cubeY = 0.5f; velY = 0.0f; spin = 0.0f; speed = 0.34f;
    for (int i = 0; i < 18; i++) obs[i].active = false;
    SpawnWave();
}

void UpdateFrame() {
    bool jump = IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    if (dead) {
        if (jump || IsKeyPressed(KEY_R)) ResetGame();
    } else {
        if ((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && lane > -1) lane--;
        if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && lane < 1) lane++;
        curX += (lane * 1.8f - curX) * 0.25f;

        if (jump && cubeY <= 0.51f) velY = 0.29f;
        cubeY += velY;
        if (cubeY > 0.5f) { velY -= 0.021f; spin += 12.0f; }
        else { cubeY = 0.5f; velY = 0.0f; spin = 0.0f; }

        speed = 0.34f + (score * 0.008f);
        if (speed > 0.72f) speed = 0.72f;
        spawnTimer += speed;
        if (spawnTimer > 8.5f) { spawnTimer = 0.0f; SpawnWave(); }

        for (int i = 0; i < 18; i++) {
            if (!obs[i].active) continue;
            obs[i].z += speed;
            float ox = obs[i].lane * 1.8f;
            if (obs[i].z > -0.65f && obs[i].z < 0.65f && curX > ox - 0.75f && curX < ox + 0.75f) {
                if (obs[i].type == 2 && cubeY + 0.45f > 1.35f) dead = true;
                else if (obs[i].type == 0 && cubeY < 1.35f) dead = true;
                else if (obs[i].type == 1 && cubeY < 1.75f) dead = true;
            }
            if (obs[i].z > 5.0f) { obs[i].active = false; score++; if (score > best) best = score; }
        }
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode3D(cam);
    DrawGrid(20, 1.8f);
    for (int i = 0; i < 18; i++) {
        if (!obs[i].active) continue;
        float ox = obs[i].lane * 1.8f;
        if (obs[i].type == 0) DrawCylinderWires((Vector3){ ox, 0.0f, obs[i].z }, 0.0f, 0.65f, 1.3f, 4, BLACK);
        else if (obs[i].type == 1) DrawCubeWires((Vector3){ ox, 0.85f, obs[i].z }, 1.1f, 1.7f, 1.1f, BLACK);
        else DrawCylinderWires((Vector3){ ox, 1.35f, obs[i].z }, 0.65f, 0.0f, 1.3f, 4, BLACK);
    }
    DrawCubeWires((Vector3){ curX, cubeY, 0.0f }, 1.0f, 1.0f, 1.0f, BLACK);
    EndMode3D();

    DrawText(TextFormat("SCORE: %i | BEST: %i | SPD: %.2fx", score, best, speed / 0.34f), 10, 10, 18, BLACK);
    if (dead) DrawText("OBLITERATED! PRESS SPACE OR CLICK TO RETRY", 25, 165, 17, BLACK);
    else DrawText("A/D OR ARROWS: LANE | SPACE/CLICK: JUMP", 45, 330, 15, DARKGRAY);
    EndDrawing();
}

int main() {
    InitWindow(480, 360, "Cube Crash 3D - Nightmare Mode");
    ResetGame();
    emscripten_set_main_loop(UpdateFrame, 60, 1);
    return 0;
}
