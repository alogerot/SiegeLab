#include "GameStateMachine.h"
#pragma once

template<typename ContextType>
template<typename StateType>
StateType* GameStateMachine<ContextType>::CreateState()
{
    StateType* state = new StateType();
    m_states.push_back(state);

    return state;
}

template<typename ContextType>
void GameStateMachine<ContextType>::Init(IGameState<ContextType>* _initialState, ContextType _context)
{
    m_currentState = _initialState;
    m_currentState->Enter(_context);
}

template<typename ContextType>
void GameStateMachine<ContextType>::Update(ContextType _context, float _dt)
{
    m_currentState->Execute(_context, _dt);

    auto next = m_currentState->TryGetNext(_context);

    if (next)
    {
        m_currentState->Exit(_context);
        m_currentState = next;
        m_currentState->Enter(_context);
    }
}

template<typename ContextType>
inline IGameState<GameContext>* GameStateMachine<ContextType>::GetState()
{
    return m_currentState;
}
