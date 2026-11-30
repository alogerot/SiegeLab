#pragma once
#include "Projectile.h"

class StandardProjectile : public Projectile
{

private:



public:
	StandardProjectile();
	StandardProjectile(base_transform_data);
	StandardProjectile(base_transform_data, Vector3);

	const std::string getType() override;
	void draw() override;
	void configurePhysics();
	void update(float dt) override;
	
};

