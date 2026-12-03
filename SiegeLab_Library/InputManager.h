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

	Vector2 mouse_pos;
	Vector2 mouse_delta;
	bool keys[(int)E_Keys::Count];
	std::map<int, bool> keys_down;
	bool mouse_button_down[7];
	float mouse_wheel_delta = 0;

private:
	void GetKeyDown();
	void GetMouseButtonDown();
	void GetMouseButtonRelease();
	void GetKeyRelease();
};

