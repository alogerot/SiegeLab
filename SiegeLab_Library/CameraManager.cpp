#include "CameraManager.h"
#include "OrbitCamera.h"

void CameraManager::Update(float _dt, Camera3D& _camera)
{
	m_camera_controller->Update(m_input, _dt, _camera);
}

CameraManager::CameraManager(int _a, InputManager* _input):
	m_input(_input)
{
	if (_a == 0)
	{
		m_camera_controller = new OrbitCamera(placement(
			{0.f, 10.f, 10.f}, 
			{0.f, 0.f, 0.f}, 
			10.f, 4.f, 25.f,
			1.5f, 20.f,10.f,80.f));
	}
	else
	{
		m_camera_controller = nullptr;
	}
}

InputManager* CameraManager::GetInput()
{
	return m_input;
}

const Camera CameraManager::GetCamera()
{
	return m_camera_controller->GetCamera();
}
