#pragma once
#include "Projectile.h"

class StandardProjectile : public Projectile
{

private:



public:
	StandardProjectile();
	StandardProjectile(BaseTransformData);
	StandardProjectile(BaseTransformData, Vector3);

	const std::string getType() override;
	void Draw() override;
	void configurePhysics();
	void Update(float _dt) override;
	
};

