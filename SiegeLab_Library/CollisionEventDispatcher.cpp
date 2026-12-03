#include "CollisionEventDispatcher.h"
#include "CollisionEventGenerator.h"
void CollisionEventDispatcher::Publish(std::vector<CollisionEvent> events)
{
	for (ICollisionListener* listener : listeners)
		for(CollisionEvent& event : events)
		{
			listener->OnCollision(event);
		}
}

void CollisionEventDispatcher::Subscribe(ICollisionListener* listener)
{
	listeners.push_back(listener);
	listener->token = max_token;
	max_token++;
}

void CollisionEventDispatcher::Unsubscribe(int token)
{
	auto it = std::find_if(listeners.begin(), listeners.end(), [token](ICollisionListener* listener) {return listener->token == token;});
	if (it != listeners.end())
	{
		listeners.erase(it);
	}
}
