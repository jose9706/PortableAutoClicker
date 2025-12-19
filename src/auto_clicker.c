/*******************************************************************************************
 *
 *   Rayclicker v1.0.0 - Autoclicker with raygui
 *
 *   LICENSE: Propietary License
 *
 *   Copyright (c) 2022 . All Rights Reserved.
 *
 *   Unauthorized copying of this file, via any medium is strictly prohibited
 *   This project is proprietary and confidential unless the owner allows
 *   usage in any other form by expresely written permission.
 *
 **********************************************************************************************/

#include "utils.h"
#include "gui.h"
#include "non_gui.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "raylib.h"
#include <stdbool.h>

#define TEXT_SIZE 128
#define SCREEN_WIDTH 545
#define SCREEN_HEIGHT 260
#define TARGET_FPS 30

static void Init()
{
    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Rayclicker");
    GuiLoadStyle("../resources/style_jungle.rgs");
    GuiSetStyle(DEFAULT, TEXT_SIZE, 10);
    SetTargetFPS(TARGET_FPS);
    
    InitClicker();
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main()
{
    Init();
    
    // Main game loop
    while (!WindowShouldClose())  // Detect window close button or ESC key
    {
        BeginDrawing();
        {
            GuiDraw();
        }
        EndDrawing();
    }

    // De-Initialization
    state.programAlive = false;
    //--------------------------------------------------------------------------------------
    CloseWindow();  // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}