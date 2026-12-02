#include "CameraManager.h"
#include "OrbitCamera.h"
#include "FreeCamera.h"

CameraManager::CameraManager(int _kind, InputManager* _input)
    : m_input(_input)
{
    Placement p(
        { 0.f, 10.f, 10.f }, { 0.f, 0.f, 0.f }, 10.f, 4.f, 25.f, 1.5f,
        20.f, 10.f, 80.f);
    if (_kind == 0)
    {
        m_camera_controller = new OrbitCamera(p);
    }
    else
    {
        m_camera_controller = new FreeCamera(p,_input);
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

void CameraManager::ChangeCamera(CameraMode _mod)
{
    Placement p = m_camera_controller->GetData();
    delete m_camera_controller;
    switch (_mod)
    {
    case CAMERA_FREE:

        m_camera_controller = new FreeCamera(p, m_input);
        break;
    case CAMERA_ORBITAL:
        p.target = { 0,0,0 };
        m_camera_controller = new OrbitCamera(p);
        break;
    }
}

Camera CameraManager::GetCamera() const
{
    return m_camera_controller->GetCamera();
}