#include "FreeCamera.h"
#include <raymath.h>

FreeCamera::FreeCamera()
{
}

FreeCamera::FreeCamera(Placement _init_data, InputManager* _input)
{
	m_data = _init_data;
	m_inputs = _input;
}

void FreeCamera::Update(InputManager* _input, float _dt, Camera3D& _camera)
{
    m_lookRotation.x -= _input->m_mouse_delta.x * m_speed;
    m_lookRotation.y += _input->m_mouse_delta.y * m_speed;
    const Vector3 up = Vector3{ 0.0f, 1.0f, 0.0f };
    const Vector3 targetOffset = Vector3{ 0.0f, 0.0f, -1.0f };

    // Left and right
    Vector3 yaw = Vector3RotateByAxisAngle(targetOffset, up, m_lookRotation.x);

    // Up and down
    Vector3 right = Vector3Normalize(Vector3CrossProduct(yaw, up));

    // Rotate view vector around right axis
    float pitchAngle = -m_lookRotation.y;
    pitchAngle = Clamp(pitchAngle, -PI / 2 + 0.0001f, PI / 2 - 0.0001f); // Clamp angle so it doesn't go past straight up or straight down
    Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);
   
    
    m_data.target = Vector3Add(m_data.position, pitch);
    
    _camera = GetCamera();
}

void FreeCamera::Reset()
{
}

Placement FreeCamera::GetData()
{
    return m_data;
}

Camera FreeCamera::GetCamera()
{
    Camera camera = { 0 };
    camera.position = m_data.position;
    camera.target = m_data.target;
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    return camera;
}

