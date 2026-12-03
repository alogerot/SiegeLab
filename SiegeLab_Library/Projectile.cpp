#include "Projectile.h"
void Projectile::registerPhysics(PhysicsWorld* world)
{
	world->RegisterSphere(id, &m_body, &m_sphere);
}


cyclone::CollisionSphere Projectile::getSphere()
{
    return m_sphere;
}
