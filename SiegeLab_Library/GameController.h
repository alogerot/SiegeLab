#pragma once
#include "CameraManager.h"
#include "Launcher.h"
#include "TrajectoryPredictory.h"
#include "GameStateMachine.h"
#include "GameContext.h"



class GameController
{
public:
	explicit GameController(SceneObjects* _scene);

	void ProcessInput();
	void Restart();
	void Destroy();
	void InitRaylibWindow(float _screenWidth = 800, float _screenHeight = 450, int _targetFPS = 60);
private:
	using StateMachine = GameStateMachine<GameContext>;

	Camera3D              m_camera{};
	CameraManager* m_camera_manager = nullptr;
	Launcher* m_launcher = nullptr;
	InputManager* m_inputs = nullptr;
	TrajectoryPredictory* m_predictory = nullptr;
	LevelBuilder* m_level_builder = nullptr;
	DamageSysteme* m_damage_systeme = nullptr;
	GameContext           m_game_context;
	StateMachine          m_state_machine;
};

