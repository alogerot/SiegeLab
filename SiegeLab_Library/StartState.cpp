#include "StartState.h"
#include <iostream>

void StartState::Enter(GameContext _context)
{
	std::cout << "Enter StartState\n";
}

void StartState::Exit(GameContext _context)
{
	std::cout << "Exit StartState\n";
}

void StartState::Execute(GameContext _context, float _dt)
{
	_context.m_inputs->Update();

	Vector2 mouse_pos = _context.m_inputs->m_mouse_pos;
	//Draw
	Rectangle textRect(25, 25, 100,50);
	if(CheckCollisionPointRec(mouse_pos,textRect))
		DrawText("PLAY", 40, 40, 30, GREEN);
	else
		DrawText("PLAY", 40, 40, 30, DARKGRAY);
}

