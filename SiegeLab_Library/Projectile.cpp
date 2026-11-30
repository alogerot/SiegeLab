#include "Projectile.h"
void Projectile::registerPhysics(PhysicsWorld* world)
{
	world->RegisterSphere(id, &m_body, &m_sphere);
}