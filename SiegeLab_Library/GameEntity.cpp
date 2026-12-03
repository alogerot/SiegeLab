#include "GameEntity.h"
void GameEntity::SetId(EntityId _id)
{
	id = _id;
}

base_transform_data GameEntity::getTransform()
{
	Vector3 pos(m_body.getPosition().x, m_body.getPosition().y, m_body.getPosition().z);
	Vector3 rota(m_body.getRotation().x, m_body.getRotation().y, m_body.getRotation().z);
	return base_transform_data{ pos, rota };
}

Model GameEntity::getModel()
{
	return m_model;
}

cyclone::RigidBody GameEntity::getRigidBody()
{
	return m_body;
}
