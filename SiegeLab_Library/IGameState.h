#pragma once
#include <functional>

template<typename ContextType>
class IGameState
{
	using Condition = std::function<bool(ContextType _context)>;
	using _State = IGameState<ContextType>;

private:

	std::vector<std::pair<Condition, _State*>> m_transitions;

public:

	virtual void Enter(ContextType _context) {}
	virtual void Execute(ContextType _context, float _dt) {}
	virtual void Exit(ContextType _context) {}

	void AddTransition(Condition _condition, _State* _newState);

	_State* TryGetNext(ContextType _context);
};

#include "IGameState.inl"