#pragma once
#include "Projectile.h"

class StandardProjectile : public Projectile
{

private:



public:
	StandardProjectile();
	StandardProjectile(BaseTransformData);
	StandardProjectile(BaseTransformData, Vector3);

	std::string GetType() override;
	void Draw() override;
	void configurePhysics();
	void Update(float _dt) override;
	
};

