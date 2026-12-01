#include "pch.h"
#include "framework.h"

#include "Game.h"
#include "CameraManager.h"
#include "PillarBlock.h"
#include "StandardProjectile.h"
#include "LevelBuilder.h"
#include "Launcher.h"
#include "TrajectoryPredictory.h"
#include <raylib.h>
#include "Canon.h"
#include "GameController.h"

void Game::Run()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - 3d camera mode");
 
    SceneObjects sceneObjects;
    GameController gameController(&sceneObjects);



    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        gameController.processInput();

        EndDrawing();
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

}
