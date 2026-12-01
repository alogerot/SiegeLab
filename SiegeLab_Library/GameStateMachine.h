#pragma once
#include <vector>
#include "IGameState.h"
#include "GameContext.h"

template<typename ContextType>
class GameStateMachine
{
private:

	std::vector<IGameState<GameContext>*> m_states;

	IGameState<GameContext>* m_currentState = nullptr;

public:

	template<typename StateType>
	StateType* CreateState();

	void Init(IGameState<ContextType>* _initialState, ContextType _context);
	void Update(ContextType _context, float _dt);
	IGameState<GameContext>* getState();
};

#include "GameStateMachine.inl"