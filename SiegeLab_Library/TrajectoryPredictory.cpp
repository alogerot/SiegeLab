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
	m_point_pos.clear();
	Vector3 vector = Vector3Scale(m_launcher->shot_settings.direction,
		m_launcher->shot_settings.projectile_speed);

	switch (m_launcher->shot_settings.projectile_kind)
	{
	case ProjectileKind::Light:
		m_fake_shoot = new StandardProjectile(base_transform_data{ {m_canon_pos.x, m_canon_pos.y, m_canon_pos.z} }, vector);
		break;
	case ProjectileKind::Heavy:
		break;
	}

	for (int i = 0; i < 200;i++)
	{
		m_fake_shoot->update(_dt);
		m_point_pos.push_back(m_fake_shoot->getTransform().position);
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