#pragma once
#include "InputManager.h"
#include "Launcher.h"
#include "TrajectoryPredictory.h"
#include "CameraManager.h"
#include "LevelBuilder.h"

class GameController;

class GameContext
{
public:

	GameController* m_game_controller = nullptr;
	InputManager* m_inputs = nullptr;
	Launcher* m_launcher = nullptr;
	TrajectoryPredictory* m_trajectory = nullptr;
	CameraManager* m_camera_manager = nullptr;
	Camera3D* m_camera = nullptr;
	SceneObjects* m_scene_objects = nullptr;
	LevelBuilder* m_level_builder = nullptr;
	DamageSysteme* m_damage_systeme = nullptr;

	GameContext() {};
	GameContext(GameController* _game_controller, InputManager* _inputs, Launcher* _launcher,
		TrajectoryPredictory* _trajectory, CameraManager* _camera_manager,
		Camera3D* _camera,LevelBuilder* _level_builder, 
		SceneObjects* _scene_objects, DamageSysteme* _damage_systeme);



};

