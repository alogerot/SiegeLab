#pragma once
enum class Phase{Enter, Exit};
struct CollisionEvent
{
	Phase phase;
	//entityA;
	//entityB;
	float impactSpeed;
};
class CollisionEventGenerator
{
public:
	//generate(contactSnapshot);
	//reset();
};

