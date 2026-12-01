#include "GameOverState.h"
#include <iostream>

void GameOverState::Enter(GameContext _context)
{
	std::cout << "Enter GameOverState\n";
}

void GameOverState::Exit(GameContext _context)
{
	std::cout << "Exit GameOverState\n";
}

void GameOverState::Execute(GameContext _context, float _dt)
{
}
