#pragma once
#include "GameContext.h"
#include "IGameState.h"


class PlayingState : public IGameState<GameContext>
{
	void Enter(GameContext _context) override;
	void Exit(GameContext _context) override;
	void Execute(GameContext _context, float _dt) override;
};

