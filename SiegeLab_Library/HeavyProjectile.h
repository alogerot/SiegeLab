#pragma once
#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
	HeavyProjectile();
	HeavyProjectile(BaseTransformData _b_data, Vector3 _initial_velocity);

	void RegisterPhysics(/*world*/) override;
	void ConfigurePhysics();
	void Update(float _dt) override;
	void Draw() override;
	std::string GetType() override;
};

