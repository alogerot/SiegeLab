#pragma once
#include "ICameraController.h"
#include "InputManager.h"

class FreeCamera : public ICameraController
{
private:
	Placement m_data;

	float m_speed = 10;
	Vector2 m_lookRotation{0,0};

	float m_mouse_sensitivity = 0.15f;
	float m_zoom_speed = 2.0f;
	
public:
	FreeCamera();
	FreeCamera(Placement _init_data);
	void Update(InputManager* _input, float _dt, Camera3D& _camera) override;
	void Reset() override;
	Placement& GetData() override;
	Camera GetCamera() override;
};

