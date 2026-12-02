#include "CameraManager.h"
#include "OrbitCamera.h"

CameraManager::CameraManager(int _kind, InputManager* _input)
    : m_input(_input)
{
    if (_kind == 0)
    {
        m_camera_controller = new OrbitCamera(Placement(
            { 0.f, 10.f, 10.f }, { 0.f, 0.f, 0.f }, 10.f, 4.f, 25.f, 1.5f,
            20.f, 10.f, 80.f));
    }
    else
    {
        m_camera_controller = nullptr;
    }
}

void CameraManager::Update(float _dt, Camera3D& _camera)
{
    m_camera_controller->Update(m_input, _dt, _camera);
}

void CameraManager::Restart()
{
    delete m_camera_controller;
    m_camera_controller = new OrbitCamera(Placement(
        { 0.f, 10.f, 10.f }, { 0.f, 0.f, 0.f }, 10.f, 4.f, 25.f, 1.5f,
        20.f, 10.f, 80.f));
}

InputManager* CameraManager::GetInput() const
{
    return m_input;
}

Camera CameraManager::GetCamera() const
{
    return m_camera_controller->GetCamera();
}