#pragma once
#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <vector>
#include <array>
#include "ObjectPool.h"
#include "CollisionEventGenerator.h"
#include "CollisionEventDispatcher.h"
class CollisionEventGenerator;
class CollisionEventDispatcher;
template<typename Type, int max_size>
class ObjectPool;
enum class ShapeKind
{
	NONE,BOX,SPHERE
};
struct PhysicsRegistration
{
	EntityId id;
	cyclone::RigidBody* body = nullptr;
	cyclone::CollisionPrimitive* colliderPtr = nullptr;
	ShapeKind kind = ShapeKind::NONE;
	bool is_fixed = false;
};
struct ContactSnapshot
{
	EntityId entityA;
	EntityId entityB;
	cyclone::Vector3 point = cyclone::Vector3();
	cyclone::Vector3 normal = cyclone::Vector3();
	cyclone::real closingSpeed = 0.0;
};

static const unsigned kMaxContacts = 100;
class PhysicsWorld
{
private:
	std::vector<ContactSnapshot>snapshots;
	std::vector<PhysicsRegistration> registrations;
	std::vector<cyclone::CollisionPlane> planes;
	void CheckCollision();
	void CheckCollisionObjects(PhysicsRegistration& registeryA,
		PhysicsRegistration& registeryB,
		cyclone::CollisionDetector& _detector,
		cyclone::CollisionData& _data);
	void CheckPlaneCollision(PhysicsRegistration& _registery,
		cyclone::CollisionPlane& _plane, cyclone::CollisionDetector& _detector,
		cyclone::CollisionData& _data);
	void AfterCollision();
	void Reset();
	void Integrate(float dt);
public:
	~PhysicsWorld();
	PhysicsWorld(int _iteration = 1000, cyclone::real = 0.001, cyclone::real = 0.001);
	void RegisterSphere(EntityId _id,cyclone::RigidBody* _body,
		cyclone::CollisionSphere* _sphere );
	void RegisterBox(EntityId _id, cyclone::RigidBody* _body,
		cyclone::CollisionBox* _box);

	void RegisterPlane(cyclone::CollisionPlane plane);
	void UnregisterObject(EntityId _id);
	void Step(float dt);
	int GetRegistrationCount() { return registrations.size(); }



	std::array<cyclone::Contact, kMaxContacts> contact_array{};
	cyclone::CollisionData data;
	cyclone::ContactResolver contactResolver;
	CollisionEventGenerator* event_generator;
	CollisionEventDispatcher* event_dispatcher;

};

