#include "PhysicsWorld.h"

void PhysicsWorld::CheckCollision(PhysicsRegistration& registeryA, 
	PhysicsRegistration& registeryB, cyclone::CollisionDetector& _detector,
	cyclone::CollisionData& _data)
{
	
	if (registeryA.kind == ShapeKind::BOX && 
		registeryB.kind == ShapeKind::BOX)
	{
		_detector.boxAndBox(static_cast<cyclone::CollisionBox>(*registeryA.colliderPtr), 
			static_cast<cyclone::CollisionBox>(*registeryB.colliderPtr), &_data);
	}
	else if (registeryA.kind == ShapeKind::BOX && 
		registeryB.kind == ShapeKind::SPHERE)
	{
		_detector.boxAndSphere(static_cast<cyclone::CollisionBox>(*registeryA.colliderPtr), 
			static_cast<cyclone::CollisionSphere>(*registeryB.colliderPtr), &_data);
	}
	else if (registeryA.kind == ShapeKind::SPHERE && 
		registeryB.kind == ShapeKind::SPHERE)
	{
		_detector.sphereAndSphere(static_cast<cyclone::CollisionSphere>(*registeryA.colliderPtr), 
			static_cast<cyclone::CollisionSphere>(*registeryB.colliderPtr), &_data);
	}
	else {
		return;
	}
	cyclone::Contact* contact = data.contactArray - 1;
	ContactSnapshot{ .point = contact->contactPoint, .normal = contact->contactNormal };
}

void PhysicsWorld::CheckPlaneCollision(PhysicsRegistration& _registery, 
	cyclone::CollisionPlane& _plane, cyclone::CollisionDetector& _detector, 
	cyclone::CollisionData& _data)
{
	if (_registery.kind == ShapeKind::BOX)
		_detector.boxAndHalfSpace(static_cast<cyclone::CollisionBox>(*_registery.colliderPtr), _plane, &_data);
	else if (_registery.kind == ShapeKind::SPHERE)
		_detector.sphereAndHalfSpace(static_cast<cyclone::CollisionSphere>(*_registery.colliderPtr), _plane, &_data);
}

void PhysicsWorld::RegisterSphere(EntityId _id, cyclone::RigidBody* _body, 
	cyclone::CollisionSphere* _sphere)
{
	registrations.push_back(PhysicsRegistration{.id = _id, .body = _body, .colliderPtr = _sphere});
}

void PhysicsWorld::RegisterBox(EntityId _id, cyclone::RigidBody* _body, 
	cyclone::CollisionBox* _box)
{
	registrations.push_back(PhysicsRegistration{ .id = _id, .body = _body, .colliderPtr = _box });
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
			if(data.contactsLeft > 0)
				CheckCollision(registrations[i], registrations[j], detector, data);
			
		}
		for (cyclone::CollisionPlane plane : planes)
		{
			if (registrations[i].is_fixed)continue;

			if (data.contactsLeft > 0)
				CheckPlaneCollision(registrations[i], plane, detector, data);
		}
	}
	contactResolver.resolveContacts(data.contactArray, data.contactCount, dt);
}

void PhysicsWorld::UpdatePosition(PhysicsRegistration& _pr)
{
	_pr.colliderPtr->body->setPosition(_pr.body->getPosition());
}

void PhysicsWorld::Reset()
{
}
