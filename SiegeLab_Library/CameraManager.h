#pragma once
#include "ICameraController.h"
#include "InputManager.h"


class CameraManager
{
public:
	CameraManager(int _kind = 0, InputManager* _input = nullptr);

	void Update(float _dt, Camera3D& _camera);
	void Restart();
	Camera GetCamera() const;
	InputManager* GetInput() const;
	void ChangeCamera(CameraMode mod);
private:
	ICameraController* m_camera_controller = nullptr;
	InputManager* m_input = nullptr;
};

