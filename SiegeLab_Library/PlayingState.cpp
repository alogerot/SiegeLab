#include "PlayingState.h"
#include <iostream>

void PlayingState::Enter(GameContext _context)
{
	std::cout << "Enter PlayingState\n";
	_context.m_level_builder->buildPillarCube(*_context.m_scene_objects);
}

void PlayingState::Exit(GameContext _context)
{
	std::cout << "Exit PlayingState\n";
}

void PlayingState::Execute(GameContext _context, float _dt)
{
	_context.m_inputs->Update();
	_context.m_launcher->Update(_dt);
	_context.m_trajectory->calculTrajectory(_dt);
	_context.m_camera_manager->update(_dt, *_context.m_camera);
	_context.m_scene_objects->updateAll(_dt);

	//Draw
	BeginMode3D(*_context.m_camera);
	_context.m_trajectory->drawTrajectory();
	_context.m_scene_objects->drawAll();
	DrawGrid(10, 1.0f);
	EndMode3D();
	DrawText("Welcome to the third dimension!", 10, 40, 20, DARKGRAY);

	DrawFPS(10, 10);

}
