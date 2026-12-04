#pragma once
#include "CollisionEventDispatcher.h"
#include "SceneObjects.h"
#include "DestructionBlock.h"
class DamageSysteme : public ICollisionListener
{
private:
	std::vector<DestructionBlock*>blocks;
public:
	DamageSysteme(SceneObjects* _scene_objects);
	void AddBlock(DestructionBlock* block);
	void AddBlock(EntityId id);
	void OnCollision(CollisionEvent event)override;
	SceneObjects* scene;
};

