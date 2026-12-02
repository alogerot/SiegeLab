#pragma once
#include "GameEntity.h"

struct Block_Data
{
	float height;
	float radius;
};

class Block : public GameEntity
{
protected:

	cyclone::CollisionBox m_collision_box;
	
public:

	virtual void Draw() = 0;
	void RegisterPhysics(/*world*/) override;
};

