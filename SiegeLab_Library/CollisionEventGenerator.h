#pragma once
#include "ObjectPool.h"
#include <cyclone/precision.h>
#include "PhysicsWorld.h"

enum class Phase{Enter, Exit};
struct ContactSnapshot;
struct CollisionEvent
{
	Phase phase;
	EntityId entityA;
	EntityId entityB;
	cyclone::real impactSpeed;
	bool operator==(ContactSnapshot snapshot);
	bool operator==(CollisionEvent other);
};
class CollisionEventGenerator
{
private:
	std::vector<CollisionEvent> events;
public:
	std::vector<CollisionEvent> dispatch_events;
	void Generate(std::vector<ContactSnapshot>& snapshots);
	void Reset();
};

