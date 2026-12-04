#include "DestructionBlock.h"

DestructionBlock::DestructionBlock(BaseTransformData _b_data, BlockData _data, cyclone::real _breakThreshold):breakThreshold(_breakThreshold)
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

void DestructionBlock::Draw()
{
	Vector3 pos{
		m_body.getPosition().x,
		m_body.getPosition().y,
		m_body.getPosition().z };
	cyclone::Vector3 rotationAxis = m_body.getRotation();
	rotationAxis.normalise();
	Vector3 rotation = {
		rotationAxis.x,
		rotationAxis.y,
		rotationAxis.z
	};
	cyclone::real angle = m_body.getRotation().magnitude();

	DrawModelEx(
		m_model, pos, rotation,
		angle, { 1,1,1 }, LIGHTGRAY);
}

void DestructionBlock::configurePhysics()
{
	m_body.setMass(2);
	m_body.setCanSleep(false);

	m_body.setMass(1.5);
	m_collision_box.body = &m_body;
	cyclone::Matrix3 inertiaTensor;
	inertiaTensor.setBlockInertiaTensor(m_collision_box.halfSize, m_body.getMass());
	m_body.setInertiaTensor(inertiaTensor);
}
