#include "Projectile.h"
void Projectile::RegisterPhysics(PhysicsWorld* world)
{
	world->RegisterSphere(id, &m_body, &m_sphere);
}


cyclone::CollisionSphere Projectile::getSphere()
{
    return m_sphere;
}
