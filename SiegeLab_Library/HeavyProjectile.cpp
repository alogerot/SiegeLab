#include "HeavyProjectile.h"

HeavyProjectile::HeavyProjectile()
{
    ConfigurePhysics();
}

HeavyProjectile::HeavyProjectile(
    BaseTransformData _b_data, Vector3 _initial_velocity)
{
    m_model = LoadModelFromMesh(GenMeshSphere(0.36, 10, 10));
    cyclone::Vector3 pos{
        _b_data.position.x, _b_data.position.y, _b_data.position.z };
    cyclone::Vector3 rota{
        _b_data.rotation.x, _b_data.rotation.y, _b_data.rotation.z };
    m_body.setPosition(pos);
    m_body.setRotation(rota);
    m_body.setVelocity(
        _initial_velocity.x, _initial_velocity.y, _initial_velocity.z);
    ConfigurePhysics();
}


void HeavyProjectile::ConfigurePhysics()
{
    m_body.setMass(2);
    m_sphere.radius = 0.36;
    m_body.setDamping(0.99, 0.99);
    m_sphere.body = &m_body;

    const double inertia = 0.4 * m_body.getMass() * m_sphere.radius * m_sphere.radius;

    cyclone::Matrix3 inertiaTensor;
    inertiaTensor.setDiagonal(inertia, inertia, inertia);
    m_body.setInertiaTensor(inertiaTensor);
}

void HeavyProjectile::Update(float dt)
{
    m_body.setAwake();
    m_body.addForce(cyclone::Vector3::GRAVITY);
    
}

void HeavyProjectile::Draw()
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
        angle, { 1,1,1 }, DARKPURPLE);
}

const std::string HeavyProjectile::GetType()
{
    return "HeavyProjectile";
}
