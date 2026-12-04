#pragma once
#include "GameContext.h"

class Conditions
{
public:

	static bool GoingRestartGame(GameContext _context);
	static bool GoingPlayingState(GameContext _context);
	static bool GoingGameOverState(GameContext _context);
};

