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

void HeavyProjectile::RegisterPhysics()
{
}

void HeavyProjectile::ConfigurePhysics()
{
    m_body.setMass(2);
    m_sphere.radius = 0.36;
    m_body.setDamping(0.99, 0.99);
}

void HeavyProjectile::Update(float _dt)
{
    m_body.setAwake();
    if (m_body.getPosition().y > 0.36)
    {
        m_body.addForce(cyclone::Vector3::GRAVITY);
    }
    else
    {
        cyclone::Vector3 vel = m_body.getVelocity();
        vel.y = 0;
        m_body.setVelocity(vel);
    }

    m_body.integrate(_dt);
}

void HeavyProjectile::Draw()
{
    Vector3 pos{
        m_body.getPosition().x, m_body.getPosition().y, m_body.getPosition().z };
    DrawModelEx(
        m_model, pos, Vector3{ 0.5f, 1.0f, 0.0f }, 0, Vector3{ 1.0f, 1.0f, 1.0f },
        DARKPURPLE);
}

std::string HeavyProjectile::GetType()
{
    return "HeavyProjectile";
}
