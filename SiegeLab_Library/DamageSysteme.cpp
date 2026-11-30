#include "pch.h"
#include "DamageSysteme.h"
#include "CollisionEventGenerator.h"
DamageSysteme::DamageSysteme(DestructionBlock* _block):block(_block)
{
}

void DamageSysteme::OnCollision(CollisionEvent event)
{

	if (event.impactSpeed >= block->breakThreshold)
	{

		scene->requestRemove(event.entityB);
	}
}
