#pragma once
#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>
#include <string>
#include <raylib.h>
#include "PhysicsWorld.h"

struct base_transform_data
{
	Vector3 position;
	Vector3 rotation;
	Vector3 scale;

	base_transform_data(
		Vector3 _pos = { 0.f,0.f,0.f }, 
		Vector3 _rota = { 0.f,0.f,0.f }, 
		Vector3 _scale = { 1.f,1.f,1.f })
	{
		position = _pos;
		rotation = _rota;
		scale = _scale;
	}
};


class GameEntity
{
protected:

	cyclone::RigidBody m_body;

	Model m_model;
	EntityId id;
public:

	//Unit-Tests
	int m_test_counter = 0;
	virtual void draw() { m_test_counter++; };



	virtual const std::string getType() { return "GameEntity"; }
	virtual void draw() = 0;
	virtual void Update(float dt) {};
	virtual void Destroy() {};
	virtual void registerPhysics(PhysicsWorld* world) = 0;
	EntityId GetId() { return id; }
	void SetId(EntityId _id);
  base_transform_data getTransform();
	Model getModel();
	cyclone::RigidBody getRigidBody();
};

