#pragma once
enum class Phase{Enter, Exit};
struct CollisionEvent
{
	Phase phase;
	EntityId entityA;
	EntityId entityB;
	float impactSpeed;
};
class CollisionEventGenerator
{
public:
	//generate(contactSnapshot);
	//reset();
};

