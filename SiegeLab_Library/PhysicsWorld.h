#pragma once
#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <vector>
#include "GameEntity.h"
#include "CollisionEventGenerator.h"
#include "CollisionEventDispatcher.h"
enum class ShapeKind
{
	NONE,BOX,SPHERE
};
struct PhysicsRegistration
{
	int id = -1;
	cyclone::RigidBody* body = nullptr;
	cyclone::CollisionPrimitive* colliderPtr = nullptr;
	ShapeKind kind = ShapeKind::NONE;
	bool is_fixed = false;
};
struct ContactSnapshot
{
	GameEntity* entityA = nullptr;
	GameEntity* entityB = nullptr;
	cyclone::Vector3 point = cyclone::Vector3();
	cyclone::Vector3 normal = cyclone::Vector3();
	cyclone::real closingSpeed = 0.0;
};
class PhysicsWorld
{
private:
	std::vector<ContactSnapshot>Snapshots;
	std::vector<PhysicsRegistration> registrations;
	std::vector<cyclone::CollisionPlane> planes;
	void CheckCollision(PhysicsRegistration& registeryA, PhysicsRegistration& registeryB, cyclone::CollisionDetector& _detector, cyclone::CollisionData& _data);
	void CheckPlaneCollision(PhysicsRegistration& _registery, cyclone::CollisionPlane& _plane, cyclone::CollisionDetector& _detector, cyclone::CollisionData& _data);
public:
	void RegisterSphere(int _id,cyclone::RigidBody* _body ,cyclone::CollisionSphere* _sphere );
	void RegisterBox(int _id, cyclone::RigidBody* _body, cyclone::CollisionBox* _box);
	void RegisterPlane(cyclone::CollisionPlane plane);
	void UnregisterObject(int _id);
	void Step(float dt);
	void UpdatePosition(PhysicsRegistration& _pr);
	void Reset();

	cyclone::CollisionData data;
	cyclone::ContactResolver contactResolver;
	CollisionEventGenerator event_generator;
	CollisionEventDispatcher event_dispatcher;

};

