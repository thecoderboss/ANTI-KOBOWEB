#include "raylib.h"
#include <emscripten/emscripten.h>

Camera3D cam = { {0.0f, 3.2f, 7.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, 45.0f, CAMERA_PERSPECTIVE };
float cubeY = 0.5f, velY = 0.0f, spin = 0.0f, spikeZ = -18.0f;
int score = 0;
bool dead = false;

void UpdateFrame() {
    bool tap = IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    if (dead) {
        if (tap) { dead = false; score = 0; spikeZ = -18.0f; cubeY = 0.5f; velY = 0.0f; }
    } else {
        if (tap && cubeY <= 0.51f) velY = 0.24f;
        cubeY += velY;
        if (cubeY > 0.5f) { velY -= 0.015f; spin += 8.0f; }
        else { cubeY = 0.5f; velY = 0.0f; spin = 0.0f; }
        spikeZ += 0.22f;
        if (spikeZ > 5.0f) { spikeZ = -18.0f; score++; }
        if (spikeZ > -0.7f && spikeZ < 0.7f && cubeY < 1.35f) dead = true;
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode3D(cam);
    DrawGrid(16, 1.0f);
    DrawCylinderWires((Vector3){ 0.0f, 0.0f, spikeZ }, 0.0f, 0.65f, 1.2f, 4, BLACK);
    DrawCubeWires((Vector3){ 0.0f, cubeY, 0.0f }, 1.0f, 1.0f, 1.0f, BLACK);
    EndMode3D();

    DrawText(TextFormat("SCORE: %i  |  FPS: 1/min (Simulated)", score), 12, 12, 18, BLACK);
    if (dead) DrawText("KOBO FROZE! TAP OR SPACE TO REBOOT", 45, 160, 18, BLACK);
    else DrawText("TAP SCREEN OR PRESS SPACE TO JUMP", 60, 320, 16, DARKGRAY);
    EndDrawing();
}

int main() {
    InitWindow(480, 360, "Cube Crash 3D");
    emscripten_set_main_loop(UpdateFrame, 30, 1);
    return 0;
}
