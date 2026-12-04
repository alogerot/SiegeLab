#pragma once
#include <map>
#include <raylib.h>
class InputManager
{
	enum class E_Keys {
		A = 0,
		Count
	};
	int raylibKeys[(int)E_Keys::Count] = { KEY_A };
public:


	void Update();

	Vector2 m_mouse_pos;
	Vector2 m_mouse_delta;
	bool m_keys[(int)E_Keys::Count];
	std::map<int, bool> m_keys_down;
	bool m_mouse_button_down[7];
	float m_mouse_wheel_delta = 0;

private:
	void GetKeyDown();
	void GetMouseButtonDown();
	void GetMouseButtonRelease();
	void GetKeyRelease();
};

