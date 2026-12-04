#include "CubeBlock.h"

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
		angle, {1,1,1}, BLUE);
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
}

