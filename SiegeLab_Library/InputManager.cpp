#include "InputManager.h"
void InputManager::Update()
{
	for (int i = 0; i < (int)E_Keys::Count; ++i)
		m_keys[i] = IsKeyDown(raylibKeys[i]);

	GetKeyDown();
	GetKeyRelease();

	GetMouseButtonDown();
	GetMouseButtonRelease();
	Vector2 old_mouse_pos = m_mouse_pos;
	m_mouse_pos = GetMousePosition();
	m_mouse_delta = { m_mouse_pos.x - old_mouse_pos.x, m_mouse_pos.y - old_mouse_pos.y };
	m_mouse_wheel_delta = GetMouseWheelMove();
}

void InputManager::GetKeyDown()
{
	int key = GetKeyPressed();
	while (key != 0)
	{
		m_keys_down[key] = true;
		key = GetKeyPressed();
	}
}

void InputManager::GetMouseButtonDown()
{
	for (int i = 0; i <= 6; i++)
	{
		if (IsMouseButtonPressed(i))
			m_mouse_button_down[i] = true;
		
	}
}

void InputManager::GetMouseButtonRelease()
{
	for (int i = 0; i <= 6; i++)
	{
		if (IsMouseButtonUp(i))
			m_mouse_button_down[i] = false;
	}
}

void InputManager::GetKeyRelease()
{
	for (std::pair<int, bool> key : m_keys_down)
	{
		if (IsKeyReleased(key.first))
			m_keys_down[key.first] = false;
	}
}
