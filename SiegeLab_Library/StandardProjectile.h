#pragma once
#include "Projectile.h"

class StandardProjectile : public Projectile
{

private:



public:
	StandardProjectile(base_transform_data);
	void Destroy()override;
	const std::string getType() override;
	void draw() override;
	void Update(float dt)override {};
	void configurePhysics();

	//c'est juste pour le test unitaire
	cyclone::RigidBody& GetBody();
	//c'est juste pour le test unitaire
	cyclone::CollisionSphere& GetSphere();
};

