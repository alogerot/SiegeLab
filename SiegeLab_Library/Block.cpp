#include "Block.h"


void Block::RegisterPhysics(PhysicsWorld* world)
{
	world->RegisterBox(id , &m_body, &m_collision_box);	
}
