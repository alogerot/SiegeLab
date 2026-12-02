#pragma once
#include "GameEntity.h"


class Projectile : public GameEntity
{
public:
	void RegisterPhysics(/*world*/) override;
	cyclone::CollisionSphere GetSphere() const;
	virtual std::string GetType() { return "Projectile"; }

protected:
	cyclone::CollisionSphere m_sphere;
};

