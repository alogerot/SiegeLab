#pragma once
#include <vector>
#include <raylib.h>
#include "Launcher.h"
#include <raymath.h>
#include "Projectile.h"

class TrajectoryPredictory
{
private:

	Vector3 m_canon_pos;
	Launcher* m_launcher;
	Projectile* m_fake_shoot;
	std::vector<Vector3> m_point_pos;
	float timer = 0;
	ShotSettings m_old_shoot_settings;

public:

	TrajectoryPredictory(Launcher* _launcher,base_transform_data  _canon_pos);
	void calculTrajectory(float _dt);
	void drawTrajectory();
};
