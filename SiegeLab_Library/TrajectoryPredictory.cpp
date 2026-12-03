#include "TrajectoryPredictory.h"
#include "StandardProjectile.h"
#include "HeavyProjectile.h"

TrajectoryPredictory::TrajectoryPredictory(Launcher* _launcher,BaseTransformData _canon_pos) :
	m_launcher(_launcher),
	m_canon_pos(_canon_pos.position)
{
}

void TrajectoryPredictory::calculTrajectory(float _dt)
{
	if (m_old_shoot_settings == m_launcher->m_shot_settings)
		return;
	m_point_pos.clear();
	Vector3 vector = Vector3Scale(m_launcher->m_shot_settings.direction,
		m_launcher->m_shot_settings.projectile_speed);

	switch (m_launcher->m_shot_settings.projectile_kind)
	{
	case ProjectileKind::Light:
		m_fake_shoot = new StandardProjectile({ m_canon_pos + Vector3{0.5,0.5,0} }, vector);
		break;
	case ProjectileKind::Heavy:
		m_fake_shoot = new HeavyProjectile({ m_canon_pos + Vector3{0.5,0.5,0} }, vector);
		break;
	}

	m_old_shoot_settings = m_launcher->m_shot_settings;
	//recreation d'un physique world mais on devrait reuperer l'original pour check 
	// les collision et enlever les balles qui on fait un contact avec un listener pour lui 
	// comme damage systeme pour les destruction cage
	PhysicsWorld world;
	m_fake_shoot->RegisterPhysics(&world);
	cyclone::CollisionPlane ground;
	ground.direction = { 0,1,0 };
	ground.offset = 0;
	world.RegisterPlane(ground);
	while(m_point_pos.size()<10)
	{
		if (timer <= 0)
		{
			m_point_pos.push_back(m_fake_shoot->GetTransform().position);
		
			timer = _dt * 10;
		}
		m_fake_shoot->Update(_dt);
		world.Step(_dt);
		timer -= _dt;
		/*ajout des checks pour le stop prédi a faire*/
	}
}



void TrajectoryPredictory::drawTrajectory()
{
	for (Vector3 pos : m_point_pos)
	{
		DrawSphere(pos, 0.075, BLACK);
	}
}
