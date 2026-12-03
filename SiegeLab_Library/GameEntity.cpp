#include "GameEntity.h"
void GameEntity::SetId(EntityId _id)
{
	id = _id;
}

BaseTransformData GameEntity::GetTransform() const
{
	Vector3 pos(m_body.getPosition().x, m_body.getPosition().y, m_body.getPosition().z);
	Vector3 rota(m_body.getRotation().x, m_body.getRotation().y, m_body.getRotation().z);
	return BaseTransformData{ pos, rota };
}

Model GameEntity::GetModel() const
{
	return m_model;
}

cyclone::RigidBody GameEntity::GetRigidBody() const
{
	return m_body;
}
