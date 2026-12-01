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
};
class CollisionEventGenerator
{
public:
	std::vector<CollisionEvent> events{};
	void Generate(std::vector<ContactSnapshot>& snapshots);
	void Reset();
};

