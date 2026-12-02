#pragma once
#include "ICameraController.h"
#include "InputManager.h"


class CameraManager
{
private:

	ICameraController* m_camera_controller;
	InputManager* m_input = nullptr;

public:

	void Update(float _dt, Camera3D& _camera);
	CameraManager(int = 0, InputManager* _input = nullptr);
	void SetActive();
	const Camera GetCamera();
	InputManager* GetInput();
	
};

