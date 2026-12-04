#include "DestructionBlock.h"
#include <rlgl.h>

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
	ConfigurePhysics();
}

void DestructionBlock::Update(float dt)
{
	m_body.addForce({ 0,-9.81,0 });
}

void DestructionBlock::Draw()
{
	const auto p = m_body.getPosition();
	const auto s = m_collision_box.halfSize;
	const auto q = m_body.getOrientation();

	const float x = static_cast<float>(q.i);
	const float y = static_cast<float>(q.j);
	const float z = static_cast<float>(q.k);
	const float w = static_cast<float>(q.r);
	const float sinHalfAngle = sqrt(x * x + y * y + z * z);

	Vector3 axis = { 0.0f, 1.0f, 0.0f };
	if (sinHalfAngle > 1e-6f)
		axis = { x / sinHalfAngle, y / sinHalfAngle, z / sinHalfAngle };

	const float angleDegrees =
		2.0f * atan2(sinHalfAngle, w) * 57.295779513f;

	rlPushMatrix();
	rlTranslatef(p.x, p.y, p.z);
	rlRotatef(angleDegrees, axis.x, axis.y, axis.z);

	DrawCube({ 0.f, 0.f, 0.f },
		2.f * s.x, 2.f * s.y, 2.0f * s.z, LIGHTGRAY);

	rlPopMatrix();
}

void DestructionBlock::ConfigurePhysics()
{
	m_body.setMass(2);
	m_body.setCanSleep(false);

	m_collision_box.body = &m_body;
	cyclone::Matrix3 inertiaTensor;
	inertiaTensor.setBlockInertiaTensor(m_collision_box.halfSize, m_body.getMass());
	m_body.setInertiaTensor(inertiaTensor);
}
