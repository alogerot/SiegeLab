#include "PhysicsWorld.h"
void PhysicsWorld::CheckCollision()
{
	cyclone::CollisionDetector detector;

	for (int i = 0; i < registrations.size(); i++)
	{
		if (registrations[i].body->getVelocity() == cyclone::Vector3() || registrations[i].body->getInverseMass() <= 0)
			registrations[i].is_fixed = true;
		else
			registrations[i].is_fixed = false;

		for (int j = 0; j < registrations.size(); j++)
		{
			if (registrations[j].body->getVelocity() == cyclone::Vector3() || registrations[j].body->getInverseMass() <= 0)
				registrations[j].is_fixed = true;
			else
				registrations[j].is_fixed = false;
			if (i == j || (registrations[i].is_fixed && registrations[j].is_fixed))continue;
			if (data.contactsLeft > 0)
				CheckCollisionObjects(registrations[i], registrations[j], detector, data);

		}
		for (cyclone::CollisionPlane& plane : planes)
		{
			if (data.contactsLeft > 0 && registrations[i].is_fixed)
				CheckPlaneCollision(registrations[i], plane, detector, data);
		}
	}
}

void PhysicsWorld::CheckCollisionObjects(PhysicsRegistration& registeryA, PhysicsRegistration& registeryB, cyclone::CollisionDetector& _detector, cyclone::CollisionData& _data)
{
	int result;
	if (registeryA.kind == ShapeKind::BOX &&
		registeryB.kind == ShapeKind::BOX)
	{
		result = _detector.boxAndBox(static_cast<cyclone::CollisionBox>(*registeryA.colliderPtr),
			static_cast<cyclone::CollisionBox>(*registeryB.colliderPtr), &_data);
	}
	else if (registeryA.kind == ShapeKind::BOX &&
		registeryB.kind == ShapeKind::SPHERE)
	{
		result = _detector.boxAndSphere(static_cast<cyclone::CollisionBox>(*registeryA.colliderPtr),
			static_cast<cyclone::CollisionSphere>(*registeryB.colliderPtr), &_data);
	}
	else if (registeryA.kind == ShapeKind::SPHERE &&
		registeryB.kind == ShapeKind::SPHERE)
	{
		result = _detector.sphereAndSphere(static_cast<cyclone::CollisionSphere>(*registeryA.colliderPtr),
			static_cast<cyclone::CollisionSphere>(*registeryB.colliderPtr), &_data);
	}
	else {
		return;
	}
	if(result != 0)
	{
		cyclone::Contact* contact = data.contactArray - 1;
		snapshots.push_back(ContactSnapshot
		{
			.entityA = registeryA.id,
			.entityB = registeryB.id,
			.point = contact->contactPoint,
			.normal = contact->contactNormal
		});
	}
}

void PhysicsWorld::CheckPlaneCollision(PhysicsRegistration& _registery,
	cyclone::CollisionPlane& _plane, cyclone::CollisionDetector& _detector, 
	cyclone::CollisionData& _data)
{
	int result = 0;
	
	if (_registery.kind == ShapeKind::BOX)
		result = _detector.boxAndHalfSpace(*static_cast<cyclone::CollisionBox*>(_registery.colliderPtr), _plane, &_data);
	else if (_registery.kind == ShapeKind::SPHERE)
		result = _detector.sphereAndHalfSpace(*static_cast<cyclone::CollisionSphere*>(_registery.colliderPtr), _plane, &_data);

	if (result != 0)
	{
		cyclone::Contact* contact = data.contactArray - 1;
		snapshots.push_back(ContactSnapshot
			{
				.entityA = _registery.id,
				.entityB = {-1,-1},
				.point = contact->contactPoint,
				.normal = contact->contactNormal
			});
	}
}

PhysicsWorld::~PhysicsWorld()
{
	delete event_generator;
	delete event_dispatcher;
}

PhysicsWorld::PhysicsWorld(int _iteration, cyclone::real posTolerance, cyclone::real velTolerance):contactResolver(_iteration, velTolerance, posTolerance)
{
	data.contactArray = contact_array.data();
	data.reset(kMaxContacts);
	data.friction = 0.8;
	data.restitution = 0.5;
	data.tolerance = 1e-4;
	event_generator = new CollisionEventGenerator();
	event_dispatcher = new CollisionEventDispatcher();
}

void PhysicsWorld::RegisterSphere(EntityId _id, cyclone::RigidBody* _body,
	cyclone::CollisionSphere* _sphere)
{
	registrations.push_back(PhysicsRegistration{.id = _id, .body = _body, .colliderPtr = _sphere, .kind = ShapeKind::SPHERE});
}

void PhysicsWorld::RegisterBox(EntityId _id, cyclone::RigidBody* _body, 
	cyclone::CollisionBox* _box)
{
	registrations.push_back(PhysicsRegistration{ .id = _id, .body = _body, .colliderPtr = _box, .kind = ShapeKind::BOX });
}

void PhysicsWorld::RegisterPlane(cyclone::CollisionPlane plane)
{
	planes.push_back(plane);
}

void PhysicsWorld::UnregisterObject(EntityId _id)
{
	auto it = std::find_if(registrations.begin(), registrations.end(),
		[_id](PhysicsRegistration r)
		{return r.id.generation == _id.generation && r.id.slot == _id.slot;}
	);

	if (it != registrations.end())
		registrations.erase(it);
}

void PhysicsWorld::Step(float dt)
{
	Reset();
	Integrate(dt);
	CheckCollision();
	contactResolver.resolveContacts(data.contactArray, data.contactCount, dt);
	AfterCollision();
	event_generator->Generate(snapshots);
	event_dispatcher->Publish(event_generator->events);
}




void PhysicsWorld::AfterCollision()
{
	for (PhysicsRegistration& registration : registrations)
	{
		registration.body->setPosition(registration.colliderPtr->body->getPosition());
	}
}

void PhysicsWorld::Reset()
{
	snapshots.clear();
#ifndef TEST_CONTACT
	data.reset(kMaxContacts);
#endif // TEST_CONTACT

	event_generator->Reset();
}

void PhysicsWorld::Integrate(float dt)
{
	for (PhysicsRegistration registration : registrations)
	{
		registration.body->integrate(dt);
		registration.colliderPtr->body->setPosition(registration.body->getPosition());

	}
}
