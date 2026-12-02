#pragma once
#include "GameContext.h"
#include "IGameState.h"

class GameOverState : public IGameState<GameContext>
{
private:

	float m_internal_timer;
	void Enter(GameContext _context) override;
	void Exit(GameContext _context) override;
	void Execute(GameContext _context, float _dt) override;
};

