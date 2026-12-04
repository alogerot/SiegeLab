#pragma once
#include "GameEntity.h"
#include "PhysicsWorld.h"

struct BlockData
{
	float height;
	float radius;
};

class Block : public GameEntity
{
protected:
	cyclone::CollisionBox m_collision_box;
  
public:
	void RegisterPhysics(PhysicsWorld* world) override;
	//c'est juste pour le test unitaire
	cyclone::CollisionBox GetColliBox() { return m_collision_box; }
	cyclone::RigidBody& GetBody() { return m_body; };
};
