#pragma once
#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
	HeavyProjectile();
	HeavyProjectile(BaseTransformData, Vector3);
	void ConfigurePhysics();
	void Update(float dt) override;
	void Draw() override;
	const std::string GetType() override;
};

