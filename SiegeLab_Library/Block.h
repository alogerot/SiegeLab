#pragma once
#include "GameEntity.h"

struct BlockData
{
	float height;
	float radius;
};

class Block : public GameEntity
{
public:
	virtual void Draw() = 0;
	void RegisterPhysics(/*world*/) override;

protected:
	cyclone::CollisionBox m_collision_box;

};