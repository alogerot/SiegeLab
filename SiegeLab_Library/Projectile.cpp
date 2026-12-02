#include "Projectile.h"


void Projectile::RegisterPhysics()
{
}

cyclone::CollisionSphere Projectile::GetSphere() const
{
	return m_sphere;
}