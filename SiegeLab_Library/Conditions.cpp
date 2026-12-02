#include "Conditions.h"
#include "InputManager.h"



bool Conditions::GoingPlayingState(GameContext _context)
{
    Vector2 mouse_pos = _context.m_inputs->m_mouse_pos;
    if (mouse_pos.x >= 25 && mouse_pos.x <= 125 &&
        mouse_pos.y >= 25 && mouse_pos.y <= 75 &&
        _context.m_inputs->m_mouse_button_down[MOUSE_LEFT_BUTTON] == true)
        return true;
    return false;
}

bool Conditions::GoingGameOverState(GameContext _context)
{
    /*if(box détruite)
        return true*/
    if (_context.m_inputs->m_keys_down[KEY_DELETE])
        return true;
    return false;
}


bool Conditions::GoingRestartGame(GameContext _context)
{
    if (_context.m_inputs->m_keys_down[KEY_R])
        return true;
    return false;
}