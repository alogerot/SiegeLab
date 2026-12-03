#pragma once
#include "GameEntity.h"
#include "PhysicsWorld.h"

struct block_data
{
	float height;
	float radius;
};

class Block : public GameEntity
{
protected:

	cyclone::CollisionBox m_collision_box;
	
public:

	virtual void draw() = 0;
	void registerPhysics(PhysicsWorld* world) override;

	//c'est juste pour le test unitaire
	cyclone::RigidBody& GetBody() { return m_body; };
};

