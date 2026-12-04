#include "GameContext.h"
#include "GameController.h"

GameContext::GameContext(GameController* _game_controller, InputManager* _inputs, Launcher* _launcher, TrajectoryPredictory* _trajectory, CameraManager* _camera_manager, Camera3D* _camera, LevelBuilder* _level_builder, SceneObjects* _scene_objects, DamageSysteme* _damage_systeme)
{
	m_game_controller = _game_controller;
	m_inputs = _inputs;
	m_launcher = _launcher;
	m_trajectory = _trajectory;
	m_camera_manager = _camera_manager;
	m_camera = _camera;
	m_level_builder = _level_builder;
	m_scene_objects = _scene_objects;
	m_damage_systeme = _damage_systeme;
}
