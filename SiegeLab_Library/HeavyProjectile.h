#pragma once
#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
	HeavyProjectile();
	HeavyProjectile(BaseTransformData, Vector3);
	void RegisterPhysics(/*world*/) override;
	void configurePhysics();
	void Update(float _dt) override;
	void Draw() override;
	const std::string getType() override;
};

