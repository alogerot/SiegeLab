#pragma once
#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>
#include <string>
#include <raylib.h>

struct BaseTransformData
{
	Vector3 position;
	Vector3 rotation;
	Vector3 scale;

	BaseTransformData(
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

	
public:

	//Unit-Tests
	int m_test_counter = 0;
	virtual void Draw() { m_test_counter++; };



	virtual const std::string GetType() { return "GameEntity"; }
	virtual void RegisterPhysics(/*world*/) {};
	virtual void Update(float dt) {};
	BaseTransformData GetTransform() const;
	Model GetModel() const;
	cyclone::RigidBody GetRigidBody() const;

	
};

