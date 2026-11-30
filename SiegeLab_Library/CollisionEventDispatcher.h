#pragma once
#include <vector>

struct CollisionEvent;
class ICollisionListener
{
public:
	int token = -1;
	virtual void OnCollision(CollisionEvent event) = 0;
};

class CollisionEventDispatcher
{
public:
	int max_token = 0;
	std::vector<ICollisionListener*>listeners;
	void Subscribe(ICollisionListener* listener);
	void Unsubscribe(int token);
	void Publish(std::vector<CollisionEvent>events);
};


