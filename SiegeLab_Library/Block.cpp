#include "Block.h"



void Block::registerPhysics(PhysicsWorld* world)
{
	world->RegisterBox(id , &m_body, &m_collision_box);	
}
