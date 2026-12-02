#pragma once

#include "ICameraController.h"
#include "InputManager.h"

struct Placement
{
    Vector3 position = { 0.f, 0.f, 0.f };
    Vector3 target = { 0.f, 0.f, 0.f };
    cyclone::real radius = 0;
    cyclone::real min_radius = 0;
    cyclone::real max_radius = 0;
    cyclone::real height = 0;
    cyclone::real speed = 0;
    cyclone::real yaw = 0;
    cyclone::real pitch = 0;
    cyclone::real min_pitch = 0;
    cyclone::real max_pitch = 0;

    Placement(
        Vector3 _pos = { 0.f, 0.f, 0.f }, Vector3 _targ = { 0.f, 0.f, 0.f },
        cyclone::real _rad = 5, cyclone::real _min_rad = 4,
        cyclone::real _max_rad = 25, cyclone::real _h = 0,
        cyclone::real _spd = 1, cyclone::real _min_pitch = 10,
        cyclone::real _max_pitch = 80)
        : position(_pos),
        target(_targ),
        radius(_rad),
        min_radius(_min_rad),
        max_radius(_max_rad),
        height(_h),
        speed(_spd),
        yaw(0),
        pitch(0),
        min_pitch(_min_pitch),
        max_pitch(_max_pitch)
    {
    }


    void SetYaw(float _yaw)
    {
        yaw = _yaw;
    }

    void Clear()
    {
        position = { 0.f, 0.f, 0.f };
        target = { 0.f, 0.f, 0.f };
        radius = -1;
        speed = 0;
        yaw = 0;
        pitch = 0;
    }
};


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
	Placement& GetData();
	void SetData(Placement _data);
	float GetRadius();
	float GetPitch();
	float GetYaw();
};

