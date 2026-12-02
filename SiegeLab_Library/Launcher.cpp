#include "Launcher.h"
#include <raymath.h>
#include <algorithm>
#include "StandardProjectile.h"
#include "HeavyProjectile.h"
#include <iostream>
#include "Canon.h"

ShotSettings::ShotSettings()
{
}
ShotSettings::ShotSettings(ProjectileKind _kind):m_projectile_kind(_kind)
{
	
}


void Launcher::RayVectorNormalize(Vector3& vector)
{
	float magnitude = sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
	if (magnitude != 0)
		vector /= magnitude;
}
void Launcher::SetAzimuth(float angle)
{
	angle = angle * PI / 180;
	Matrix rotateMatrix = MatrixRotateY(angle);
	
	m_shot_settings.m_direction *= rotateMatrix;

	RayVectorNormalize(m_shot_settings.m_direction);
}


void Launcher::SetElevation(float angle)
{
	angle = angle * PI / 180;
	Matrix rotateMatrix = MatrixRotateZ(angle);
	m_shot_settings.m_direction *= rotateMatrix;

	RayVectorNormalize(m_shot_settings.m_direction);
	
}


Launcher::Launcher() :m_input(nullptr), m_projectile_speed(0)
{
}

Launcher::Launcher(float _yaw, float _pitch, float _projectile_speed, InputManager* _input, ProjectileKind kind, SceneObjects* s) : m_shot_settings(kind),
m_input(_input)
{
	
	SetYaw(_yaw);
	SetPitch(_pitch);

	m_projectile_speed = std::clamp(_projectile_speed, m_projectile_speed_min, m_projectile_speed_max);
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
	if (m_input->m_keys_down[KEY_Q])
		ChangeYaw(m_rotation_speed * dt);
	if (m_input->m_keys_down[KEY_D])
		ChangeYaw(-m_rotation_speed * dt);
	if (m_input->m_keys_down[KEY_S])
		ChangePitch(-m_rotation_speed * dt);
	if (m_input->m_keys_down[KEY_Z])
		ChangePitch(m_rotation_speed * dt);
	if (m_input->m_keys_down[KEY_A])
		m_shot_settings.m_projectile_speed -= 4 * dt;
	if (m_input->m_keys_down[KEY_E])
		m_shot_settings.m_projectile_speed += 4 * dt;
	if (m_input->m_keys_down[KEY_ONE])
		m_shot_settings.m_projectile_kind = ProjectileKind::Light;
	if (m_input->m_keys_down[KEY_TWO])
		m_shot_settings.m_projectile_kind = ProjectileKind::Heavy;
	if (m_input->m_keys_down[KEY_SPACE])
		shoot(dt);
	m_shoot_cd -= dt;
}

void Launcher::shoot(float dt)
{
	if (m_shoot_cd > 0)
	{
		return;
	}
	switch (m_shot_settings.m_projectile_kind)
	{
	case ProjectileKind::Light:
		std::cout << "shoot\n";
		m_scene->create_Entity<StandardProjectile>(m_scene->getCanon()->GetPosition(), m_shot_settings.m_direction * m_shot_settings.m_projectile_speed);
		m_shoot_cd = 2;
		break;
	case ProjectileKind::Heavy:
		std::cout << "shoot\n";
		scene->create_Entity<HeavyProjectile>(scene->getCanon()->getPosition(), shot_settings.direction * shot_settings.projectile_speed);
		m_shoot_cd = 2;
	} 
}
