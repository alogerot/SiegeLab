#include "StandardProjectile.h"

StandardProjectile::StandardProjectile()
{
	ConfigurePhysics();
}



StandardProjectile::StandardProjectile(BaseTransformData _b_data)
{
	m_model = LoadModelFromMesh(GenMeshSphere(0.28, 10, 10));
	cyclone::Vector3 pos{ _b_data.position.x, _b_data.position.y, _b_data.position.z };
	cyclone::Vector3 rota{ _b_data.rotation.x, _b_data.rotation.y, _b_data.rotation.z };
	m_body.setPosition(pos);
	m_body.setRotation(rota);

	ConfigurePhysics();
}

StandardProjectile::StandardProjectile(BaseTransformData _b_data, Vector3 _initial_velocity)
{
	m_model = LoadModelFromMesh(GenMeshSphere(0.28, 10, 10));
	cyclone::Vector3 pos{ _b_data.position.x, _b_data.position.y, _b_data.position.z };
	cyclone::Vector3 rota{ _b_data.rotation.x, _b_data.rotation.y, _b_data.rotation.z };
	m_body.setPosition(pos);
	m_body.setRotation(rota);
	m_body.setVelocity(_initial_velocity.x, _initial_velocity.y, _initial_velocity.z);
	m_body.setDamping(1,1);

	ConfigurePhysics();
}

const std::string StandardProjectile::GetType()
{
	return "StandardProjectile";
}
void StandardProjectile::Destroy()
{
	UnloadModel(m_model);
}


void StandardProjectile::Draw()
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
		angle, { 1,1,1 }, RED);
}

void StandardProjectile::Update(float dt)
{
	m_body.setAwake();
	m_body.addForce(cyclone::Vector3::GRAVITY);
}

void StandardProjectile::ConfigurePhysics()
{
	m_body.setMass(1);
	m_body.setDamping(0.99,0.99);
	m_sphere.radius = 0.28;
	m_sphere.body = &m_body;

	const double inertia = 0.4 * m_body.getMass() * m_sphere.radius * m_sphere.radius;

	cyclone::Matrix3 inertiaTensor;
	inertiaTensor.setDiagonal(inertia, inertia, inertia);
	m_body.setInertiaTensor(inertiaTensor);

}

cyclone::RigidBody& StandardProjectile::GetBody()
{
	return m_body;
}

cyclone::CollisionSphere& StandardProjectile::GetSphere()
{
	return m_sphere;
}



