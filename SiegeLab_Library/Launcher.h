#pragma once
#include "InputManager.h"
#include "SceneObjects.h"


enum class ProjectileKind
{
	Heavy,
	Light,
};


struct ShotSettings
{
	Vector3 origin = { 0.f, 0.f, 0.f };
	float projectile_speed = 0;
	ProjectileKind projectile_kind = ProjectileKind::Light;
	Vector3 direction = { 1.f, 0.f, 0.f };

	ShotSettings() {};
	ShotSettings(ProjectileKind _kind);

	bool operator==(ShotSettings shot)
	{
		bool test1 = (this->direction.x == shot.direction.x
			&& this->direction.y == shot.direction.y
			&& this->direction.z == shot.direction.z);
		bool test2 = (projectile_speed == shot.projectile_speed);
		bool test3 = (projectile_kind == shot.projectile_kind);
		return test1 && test2 && test3;
	}
};



class Launcher
{
public:
	Launcher();
	Launcher(float _yaw, float _pitch, float _projectile_speed,
		InputManager* _input = nullptr, ProjectileKind _kind = ProjectileKind::Light,
		SceneObjects* _s = nullptr);
	ShotSettings m_shot_settings;
	void RayVectorNormalize(Vector3& _vector);
	void Restart();

	void SetYaw(float _angle);
	void ChangeYaw(float _angle);
	void SetAzimuth(float _angle);

	void SetPitch(float _angle);
	void ChangePitch(float _angle);
	void SetElevation(float _angle);

	float GetYaw();
	float GetPitch();
	float GetProjectileSpeed();

	

	void Update(float _dt);

	void Shoot(float _dt);
private:


	void UpdateTransformShoot(float _dt);
	Sound m_shoot_sound;
	float m_shoot_cd;
	SceneObjects* m_scene;
	InputManager* m_input;
	float m_yaw = 0, m_yaw_min = -30, m_yaw_max = 30;
	float m_pitch = 0, m_pitch_min = 5, m_pitch_max = 55;
	float m_rotation_speed = 10;
	float m_projectile_speed, m_projectile_speed_min = 8, m_projectile_speed_max = 22;
	 
};

