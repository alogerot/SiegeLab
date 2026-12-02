#pragma once
#include "InputManager.h"
#include "SceneObjects.h"

enum class ProjectileKind{Heavy, Light};
class ShotSettings
{
public:
	Vector3 m_origin;
	float m_projectile_speed = 0;
	ProjectileKind m_projectile_kind;
	ShotSettings();
	ShotSettings(ProjectileKind _kind);
	
	bool operator==(ShotSettings shot)
	{
		bool test1 = (this->m_direction.x == shot.m_direction.x
			&& this->m_direction.y == shot.m_direction.y
			&& this->m_direction.z == shot.m_direction.z);
		bool test2 = (m_projectile_speed == shot.m_projectile_speed);
		bool test3 = (m_projectile_kind == shot.m_projectile_kind);
		return test1 && test2 && test3;
	}
	Vector3 m_direction{1,0,0};
private:
};


class Launcher
{
public:
	Launcher();
	Launcher(float _yaw, float _pitch, float _projectile_speed, InputManager* _input = nullptr, ProjectileKind _kind = ProjectileKind::Light, SceneObjects* _s = nullptr);
	ShotSettings m_shot_settings;
	void RayVectorNormalize(Vector3& vector);


	void SetYaw(float _angle);
	void ChangeYaw(float _angle);
	void SetAzimuth(float _angle);

	void SetPitch(float _angle);
	void ChangePitch(float _angle);
	void SetElevation(float _angle);

	float GetYaw();
	float GetPitch();
	float GetProjectileSpeed();

	

	void Update(float dt);

	void shoot(float dt);
private:

	float m_shoot_cd;
	SceneObjects* m_scene;
	InputManager* m_input;
	float m_yaw = 0, m_yaw_min = -30, m_yaw_max = 30;
	float m_pitch = 0, m_pitch_min = 5, m_pitch_max = 55;
	float m_rotation_speed = 10;
	float m_projectile_speed, m_projectile_speed_min = 8, m_projectile_speed_max = 22;

	 
};

