#include "pch.h"
#include "framework.h"

#include "Game.h"
#include "GameController.h"

void Game::Run()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    SceneObjects sceneObjects;
    GameController gameController(&sceneObjects);
    
    //--------------------------------------------------------------------------------------
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        gameController.ProcessInput();
        EndDrawing();
    }
    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

}
