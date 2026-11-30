#pragma once
#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
	HeavyProjectile();
	void draw()override {};
	void Update(float dt)override;
	const std::string getType() override;
};

