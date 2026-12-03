#include "GameOverState.h"
#include <iostream>
#include "GameController.h"

void GameOverState::Enter(GameContext _context)
{
	std::cout << "Enter GameOverState\n";
}

void GameOverState::Exit(GameContext _context)
{
	std::cout << "Exit GameOverState\n";
	_context.m_game_controller->Restart();
}

void GameOverState::Execute(GameContext _context, float _dt)
{
	_context.m_inputs->Update();
	if (m_internal_timer > 1)
		DrawText("- PRESS R TO RESTART - ", 200, 200, 30, GOLD);
	else if (m_internal_timer <= 0)
		m_internal_timer = 2;
	DrawText("You Win", 300, 50, 30, GREEN);

	m_internal_timer -= _dt;
}
