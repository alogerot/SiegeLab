#include "CubeBlock.h"
#include <rlgl.h>

CubeBlock::CubeBlock(BaseTransformData _b_data, float _size)
{
	m_model = LoadModelFromMesh(GenMeshCube(_size, _size, _size));
	cyclone::Vector3 pos{ _b_data.position.x, _b_data.position.y, _b_data.position.z };
	cyclone::Vector3 rota{ _b_data.rotation.x, _b_data.rotation.y, _b_data.rotation.z };
	m_collision_box.halfSize = cyclone::Vector3(_size,_size,_size)*0.5;
	m_body.setPosition(pos);
	m_body.setRotation(rota);
	m_body.setDamping(1, 1);
	m_body.setCanSleep(false);

	ConfigurePhysics();
}

void CubeBlock::Draw()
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
		2.f * s.x, 2.f * s.y, 2.0f * s.z, RED);

	rlPopMatrix();
}

void CubeBlock::Destroy()
{
	UnloadModel(m_model);
}

void CubeBlock::Update(float dt)
{
	m_body.addForce({ 0,-9.81,0 });
}

void CubeBlock::ConfigurePhysics()
{
	m_body.setMass(1.5);
	m_collision_box.body = &m_body;
	cyclone::Matrix3 inertiaTensor;
	inertiaTensor.setBlockInertiaTensor(m_collision_box.halfSize, m_body.getMass());
	m_body.setInertiaTensor(inertiaTensor);

}

