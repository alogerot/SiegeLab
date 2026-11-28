#pragma once
#include "CollisionEventGenerator.h"
class CollisionEventDispatcher
{
public:
	//subscribe(listener);
	//unsubscribe(token);
	//publish(events);

};

class ICollisionListener
{
public:
	virtual void OnCollision(CollisionEvent event) = 0;
};
