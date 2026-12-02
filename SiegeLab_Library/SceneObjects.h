#pragma once
#include "ObjectPool.h"
#include "GameEntity.h"
#include "PhysicsWorld.h"

class SceneObjects
{
private:
	ObjectPool<GameEntity, 10> m_obj_pool;
	PhysicsWorld* world = nullptr;

public:

	void SetPhysicWorld(PhysicsWorld* _world) { world = _world; };
	template<typename Type, typename... Args>
	EntityId create_Entity(Args&& ... _args);

	GameEntity* get(EntityId _id);

	void requestRemove(EntityId _id);
	void flushRemovals();

	void Start();
	void Update(float dt);
	void drawAll();
};


template<typename Type,typename... Args>
EntityId SceneObjects::create_Entity(Args&& ... _args)
{
	EntityId id = m_obj_pool.create<Type>(std::forward<Args>(_args)...);
	m_obj_pool.get(id)->SetId(id);
	return id;
}

