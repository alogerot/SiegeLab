#pragma once
#include "CollisionEventDispatcher.h"
#include "SceneObjects.h"
#include "DestructionBlock.h"
class DamageSysteme : public ICollisionListener
{
private:
	DestructionBlock* block;
public:
	DamageSysteme(DestructionBlock* _block);
	void OnCollision(CollisionEvent event)override;
	SceneObjects* scene;
};

