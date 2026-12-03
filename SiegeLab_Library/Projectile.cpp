#include "Projectile.h"
void Projectile::RegisterPhysics(PhysicsWorld* world)
{
	world->RegisterSphere(id, &m_body, &m_sphere);
}


cyclone::CollisionSphere Projectile::GetSphere()
{
	return m_sphere;
}