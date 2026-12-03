#pragma once
#include "Projectile.h"

class StandardProjectile : public Projectile
{

private:



public:
	StandardProjectile();
	StandardProjectile(Base_transform_data);
	StandardProjectile(Base_transform_data, Vector3);
	void Destroy()override;

	const std::string GetType() override;
	void Draw() override;
	void Update(float dt)override;
	void ConfigurePhysics();

	//c'est juste pour le test unitaire
	cyclone::RigidBody& GetBody();
	//c'est juste pour le test unitaire
	cyclone::CollisionSphere& GetSphere();
};

