#pragma once
#include "GameEntity.h"


class Projectile : public GameEntity
{
protected:

	cyclone::CollisionSphere m_sphere{};

public:
	cyclone::CollisionSphere GetSphere();
	virtual const std::string GetType() { return "Projectile"; }

	void RegisterPhysics(PhysicsWorld* world) override;
};

