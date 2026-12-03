#include "pch.h"
#include "framework.h"

#include "Game.h"
#include "GameController.h"

void Game::Run()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    SceneObjects sceneObjects;
    PhysicsWorld world; //zaworldo
    sceneObjects.SetPhysicWorld(&world);
    GameController gameController(&sceneObjects);
    
    //--------------------------------------------------------------------------------------
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        float dt = 1.0 / 60.0;
        // Update
        //----------------------------------------------------------------------------------
        
//         input.Update();
//         sceneObjects.Update(dt);
//         world.Step(dt);

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
        ClearBackground(RAYWHITE);
        gameController.ProcessInput();
        EndDrawing();
    }
    // De-Initialization
    //--------------------------------------------------------------------------------------
    gameController.Destroy();
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

}
