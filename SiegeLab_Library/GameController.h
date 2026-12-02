#pragma once
#include "CameraManager.h"
#include "Launcher.h"
#include "TrajectoryPredictory.h"
#include "GameStateMachine.h"
#include "GameContext.h"



class GameController
{
private:
	Camera3D m_camera;
	CameraManager* m_camera_manager;

	Launcher* m_launcher;

	InputManager* m_inputs;

	TrajectoryPredictory* m_predictory;

	LevelBuilder* m_levelBuilder;

	GameContext m_game_context;
	GameStateMachine<GameContext> m_state_machine;

public:

	GameController(SceneObjects* _scene);


	void ProcessInput();
	void Restart();


};

