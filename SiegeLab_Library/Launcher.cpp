#include "Launcher.h"
#include <raymath.h>
#include <algorithm>
#include "StandardProjectile.h"
#include "HeavyProjectile.h"
#include <iostream>
#include "Canon.h"


ShotSettings::ShotSettings(ProjectileKind _kind) : projectile_kind(_kind)
{
}

void Launcher::RayVectorNormalize(Vector3& vector)
{
	float magnitude = sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
	if (magnitude != 0)
		vector /= magnitude;
}

void Launcher::Restart()
{
	SetYaw(0);
	SetPitch(54);
	m_projectile_speed = std::clamp(15.f, m_projectile_speed_min, m_projectile_speed_max);
}

void Launcher::SetAzimuth(float _angle)
{
	float radians = _angle * PI / 180;
	Matrix rotate_matrix = MatrixRotateY(radians);

	m_shot_settings.direction *= rotate_matrix;

	RayVectorNormalize(m_shot_settings.direction);
}


void Launcher::SetElevation(float _angle)
{
	float radians = _angle * PI / 180;
	Matrix rotate_matrix = MatrixRotateZ(radians);
	m_shot_settings.direction *= rotate_matrix;

	RayVectorNormalize(m_shot_settings.direction);
}


Launcher::Launcher() :m_input(nullptr), m_projectile_speed(0)
{

}

Launcher::Launcher(float _yaw, float _pitch, float _projectile_speed, InputManager* _input, ProjectileKind kind, SceneObjects* s) : m_shot_settings(kind),
m_input(_input)
{
	m_shoot_sound = LoadSound("Assets/Sounds/ShootSound.mp3");
	SetYaw(_yaw);
	SetPitch(_pitch);

	m_projectile_speed = std::clamp(_projectile_speed, m_projectile_speed_min, m_projectile_speed_max);
	m_shot_settings.projectile_speed = m_projectile_speed;
	m_scene = s;
	if(s !=nullptr)
		s->setupCanon(this);
}

void Launcher::SetYaw(float angle)
{
	float tmp = m_yaw;
	m_yaw = std::clamp(angle, m_yaw_min, m_yaw_max);
	SetAzimuth(m_yaw - tmp);
}

void Launcher::SetPitch(float angle)
{
	float tmp = m_pitch;
	m_pitch = std::clamp(angle, m_pitch_min, m_pitch_max);
	SetElevation(m_pitch - tmp);
}
void Launcher::ChangeYaw(float angle)
{
	float tmp = m_yaw;
	m_yaw = std::clamp(m_yaw+angle, m_yaw_min, m_yaw_max);
	SetAzimuth(m_yaw - tmp);

}
void Launcher::ChangePitch(float angle)
{
	float tmp = m_pitch;
	m_pitch = std::clamp(m_pitch + angle, m_pitch_min, m_pitch_max);
	SetElevation(m_pitch - tmp);
}

float Launcher::GetYaw()
{
	return m_yaw;
}

float Launcher::GetPitch()
{
	return m_pitch;
}
float Launcher::GetProjectileSpeed()
{
	return m_projectile_speed;
}



void Launcher::Update(float dt)
{
	if (m_input == nullptr)
		return;
	UpdateTransformShoot(dt);
	if (m_input->m_keys_down[KEY_ONE])
		m_shot_settings.projectile_kind = ProjectileKind::Light;
	if (m_input->m_keys_down[KEY_TWO])
		m_shot_settings.projectile_kind = ProjectileKind::Heavy;
	if (m_input->m_keys_down[KEY_SPACE])
		Shoot(dt);
	m_shoot_cd -= dt;
}

void Launcher::UpdateTransformShoot(float _dt)
{
	if (m_input->m_keys_down[KEY_Q])
		ChangeYaw(m_rotation_speed * _dt);
	if (m_input->m_keys_down[KEY_D])
		ChangeYaw(-m_rotation_speed * _dt);
	if (m_input->m_keys_down[KEY_S])
		ChangePitch(-m_rotation_speed * _dt);
	if (m_input->m_keys_down[KEY_Z])
		ChangePitch(m_rotation_speed * _dt);
	if (m_input->m_keys_down[KEY_A])
	{
		float new_speed = std::clamp(m_shot_settings.projectile_speed -= 4 * _dt,
			m_projectile_speed_min, m_projectile_speed_max);
		m_shot_settings.projectile_speed = new_speed;

	}
	if (m_input->m_keys_down[KEY_E])
	{
		float new_speed = std::clamp(m_shot_settings.projectile_speed += 4 * _dt,
			m_projectile_speed_min, m_projectile_speed_max);
		m_shot_settings.projectile_speed = new_speed;
	}
}

void Launcher::Shoot(float dt)
{
	if (m_shoot_cd > 0)
	{
		return;
	}
	PlaySound(m_shoot_sound);
	m_shoot_cd = 2;
	Vector3 position = m_scene->GetCanon()->GetPosition() + Vector3{0.5, 0.5, 0};
	Vector3 velocity =
		m_shot_settings.direction * m_shot_settings.projectile_speed;
	switch (m_shot_settings.projectile_kind)
	{
	case ProjectileKind::Light:
	{
		EntityId id = m_scene->CreateEntity<StandardProjectile>(position, velocity);
		m_scene->get(id)->RegisterPhysics(m_scene->GetPhysicWorld());
		break;
	}
	case ProjectileKind::Heavy:
	{
		EntityId id = m_scene->CreateEntity<HeavyProjectile>(position, velocity);
		m_scene->get(id)->RegisterPhysics(m_scene->GetPhysicWorld());
		break;
	}
	}
}
