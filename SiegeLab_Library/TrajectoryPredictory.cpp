#include "TrajectoryPredictory.h"
#include "StandardProjectile.h"
#include "HeavyProjectile.h"

TrajectoryPredictory::TrajectoryPredictory(Launcher* _launcher,base_transform_data _canon_pos) :
	m_launcher(_launcher),
	m_canon_pos(_canon_pos.position)
{
}

void TrajectoryPredictory::calculTrajectory(float _dt)
{
	if (m_old_shoot_settings == m_launcher->shot_settings)
		return;
	m_point_pos.clear();
	Vector3 vector = Vector3Scale(m_launcher->shot_settings.direction,
		m_launcher->shot_settings.projectile_speed);

	switch (m_launcher->shot_settings.projectile_kind)
	{
	case ProjectileKind::Light:
		m_fake_shoot = new StandardProjectile(base_transform_data{ {m_canon_pos.x, m_canon_pos.y, m_canon_pos.z} }, vector);
		break;
	case ProjectileKind::Heavy:
		m_fake_shoot = new HeavyProjectile(base_transform_data{ {m_canon_pos.x, m_canon_pos.y, m_canon_pos.z} }, vector);
		break;
	}

	m_old_shoot_settings = m_launcher->shot_settings;
	while(m_point_pos.size()<10)
	{
		if (timer <= 0)
		{
			m_point_pos.push_back(m_fake_shoot->getTransform().position);
			timer = _dt * 10;
		}
		m_fake_shoot->update(_dt);
		timer -= _dt;
		/*ajout des checks pour le stop prédi a faire*/
	}
}

void TrajectoryPredictory::drawTrajectory()
{
	for (Vector3 pos : m_point_pos)
	{
		DrawSphere(pos, 0.10, BLACK);
	}
}