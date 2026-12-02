#include "DestructionBlock.h"

DestructionBlock::DestructionBlock(base_transform_data _b_data, block_data _data, cyclone::real _breakThreshold):breakThreshold(_breakThreshold)
{
	m_model = LoadModelFromMesh(GenMeshCube(_data.radius, _data.height, _data.radius));
	cyclone::Vector3 pos{ _b_data.position.x, _b_data.position.y, _b_data.position.z };
	cyclone::Vector3 rota{ _b_data.rotation.x, _b_data.rotation.y, _b_data.rotation.z };
	m_collision_box.halfSize = { _data.radius / 2, _data.height / 2, _data.radius / 2 };
	m_body.setPosition(pos);
	m_body.setRotation(rota);
	m_body.setDamping(1,1);

	m_collision_box.body = &m_body;
	configurePhysics();
}

void DestructionBlock::Update(float dt)
{
	m_body.addForce({ 0,-9.81,0 });
}

void DestructionBlock::draw()
{
	Vector3 pos{ m_body.getPosition().x, m_body.getPosition().y, m_body.getPosition().z };
	DrawModelEx(m_model, pos, Vector3{ 0.5f, 1.0f, 0.0f },
		0, Vector3{ 1.0f, 1.0f, 1.0f }, LIGHTGRAY);
}

void DestructionBlock::configurePhysics()
{
	m_body.setMass(2);
	m_body.setCanSleep(false);
}
