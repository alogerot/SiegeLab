#include "pch.h"
#include "DamageSysteme.h"
#include "CollisionEventGenerator.h"


DamageSysteme::DamageSysteme(SceneObjects* _scene_objects):scene(_scene_objects)
{
}

void DamageSysteme::AddBlock(DestructionBlock* block)
{
	blocks.push_back(block);
}

void DamageSysteme::OnCollision(CollisionEvent event)
{

	for (DestructionBlock* block : blocks)
	{
		if (block->GetId() == event.entityA)
		{
			if (event.impactSpeed >= block->breakThreshold)
			{
				scene->requestRemove(event.entityA);
				auto it = std::find_if(blocks.begin(), blocks.end(), [event](DestructionBlock* block) {return event.entityA == block->GetId();});
				if (it != blocks.end())blocks.erase(it);
				continue;
			}
		}
	}
}
