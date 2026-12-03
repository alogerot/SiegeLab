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
private:
	std::vector<ICollisionListener*>listeners;
public:
	int max_token = 0;
	void Subscribe(ICollisionListener* listener);
	void Unsubscribe(int token);
	void Publish(std::vector<CollisionEvent>events);
};


