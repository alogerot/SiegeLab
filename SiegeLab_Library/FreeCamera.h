#pragma once
#include "ICameraController.h"
#include "InputManager.h"

class FreeCamera : public ICameraController
{
private:
	InputManager* m_inputs;
	Placement m_data;

	float m_speed = 10;
	Vector2 m_lookRotation{0,0};
	
public:
	FreeCamera();
	FreeCamera(Placement _init_data, InputManager* _input);
	void Update(InputManager* _input, float _dt, Camera3D& _camera) override;
	void Reset() override;
	Placement GetData() override;
	Camera GetCamera() override;
};

