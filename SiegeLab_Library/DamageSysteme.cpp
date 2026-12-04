#include "pch.h"
#include "DamageSysteme.h"
#include "CollisionEventGenerator.h"


DamageSysteme::DamageSysteme(SceneObjects* _scene_objects):scene(_scene_objects)
{
}

void DamageSysteme::AddBlock(DestructionBlock* _block)
{
	blocks.push_back(_block);
}
void DamageSysteme::AddBlock(EntityId _id)
{
	blocks.push_back(static_cast<DestructionBlock*>(scene->get(_id)));
}

void DamageSysteme::OnCollision(CollisionEvent _event)
{

	for (DestructionBlock* block : blocks)
	{
		if (block->GetId() == _event.entityA)
		{
			if (_event.impactSpeed >= block->breakThreshold)
			{

				scene->requestRemove(_event.entityA);
				auto it = std::find_if(blocks.begin(), blocks.end(), [_event](DestructionBlock* block) {return _event.entityA == block->GetId();});
				if (it != blocks.end())blocks.erase(it);
				continue;
			}
		}
		if(block->GetId() == _event.entityB)
		{
			if (_event.impactSpeed >= block->breakThreshold)
			{

				scene->requestRemove(_event.entityB);
				auto it = std::find_if(blocks.begin(), blocks.end(), [_event](DestructionBlock* block) {return _event.entityB == block->GetId();});
				if (it != blocks.end())blocks.erase(it);
				continue;
			}
		}	
	}
}
