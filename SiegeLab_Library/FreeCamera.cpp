#include "FreeCamera.h"
#include <raymath.h>
#include <algorithm>

FreeCamera::FreeCamera()
{
	m_data.position = { 0.0f, 5.0f, 10.0f };
	m_data.yaw = 180.0f;     // regarde vers -Z (vers l'origine depuis +Z)
	m_data.pitch = -26.565f;   // atan2(5, 10) : inclinée vers le bas pour viser l'origine
	m_data.target = { 0.0f, 0.0f, 0.0f };
}

FreeCamera::FreeCamera(Placement _init_data)
{
	m_data = _init_data;
}

void FreeCamera::Update(InputManager* _input, float _dt, Camera3D& _camera)
{
	if (_input)
	{
		if (_input->m_mouse_button_down[MOUSE_BUTTON_RIGHT])
		{
			m_data.yaw -= _input->m_mouse_delta.x * m_mouse_sensitivity;
			m_data.pitch -= _input->m_mouse_delta.y * m_mouse_sensitivity;
		}
		m_data.pitch = std::clamp((float)m_data.pitch, -89.0f, 89.0f);

		float yawRad = m_data.yaw * DEG2RAD;
		float pitchRad = m_data.pitch * DEG2RAD;

		Vector3 forward = {
			cosf(pitchRad) * sinf(yawRad),
			sinf(pitchRad),
			cosf(pitchRad) * cosf(yawRad)
		};
		Vector3 up = { 0, 1, 0 };
		Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, up));


		float speed = m_data.speed;
		if (_input->m_keys_down[KEY_LEFT_SHIFT])
			speed *= 3.0f;

		Vector3 move = { 0, 0, 0 };
		if (_input->m_keys_down[KEY_UP])    move = Vector3Add(move, forward);
		if (_input->m_keys_down[KEY_DOWN])  move = Vector3Subtract(move, forward);
		if (_input->m_keys_down[KEY_RIGHT]) move = Vector3Add(move, right);
		if (_input->m_keys_down[KEY_LEFT])  move = Vector3Subtract(move, right);
		if (_input->m_keys_down[KEY_PAGE_UP])   move = Vector3Add(move, up);
		if (_input->m_keys_down[KEY_PAGE_DOWN]) move = Vector3Subtract(move, up);

		if (Vector3Length(move) > 0.0f)
		{
			move = Vector3Scale(Vector3Normalize(move), speed * _dt); 
			m_data.position = Vector3Add(m_data.position, move);
		}


		m_data.position = Vector3Add(m_data.position,
			Vector3Scale(forward, _input->m_mouse_wheel_delta * m_zoom_speed));

		m_data.target = Vector3Add(m_data.position, forward);
	}

	_camera = GetCamera();
}

void FreeCamera::Reset()
{
}

Placement& FreeCamera::GetData()
{
    return m_data;
}

Camera FreeCamera::GetCamera()
{
    Camera camera = { 0 };
    camera.position = m_data.position;
    camera.target = m_data.target;
	camera.up = { 0,1,0 };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    return camera;
}

