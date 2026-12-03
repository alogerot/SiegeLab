#pragma once

#include "ICameraController.h"
#include "InputManager.h"

class OrbitCamera : public ICameraController
{
private:

	Placement m_data;
	

public:
	OrbitCamera();
	OrbitCamera(Placement _init_data);
	void Update(InputManager* _input, float _dt, Camera3D& _camera) override;
	void Reset() override;
	Camera GetCamera() override;
	Placement& GetData() override;
	void SetData(Placement _data);
	float GetRadius();
	float GetPitch();
	float GetYaw();
};

