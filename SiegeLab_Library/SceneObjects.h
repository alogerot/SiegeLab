#pragma once
#include "ObjectPool.h"
#include "GameEntity.h"
#include "PhysicsWorld.h"
class Launcher;
class Canon;
class SceneObjects
{
private:
	PhysicsWorld* world = nullptr;
	ObjectPool<GameEntity, 100> m_obj_pool;
	Canon* m_canon_model;

public:

	SceneObjects();
  void SetPhysicWorld(PhysicsWorld* _world) { world = _world; };
	template<typename Type, typename... Args>
	EntityId create_Entity(Args&& ... _args);
	void setupCanon(Launcher* _launcher);
	GameEntity* get(EntityId _id);
	Canon* getCanon();
	void requestRemove(EntityId _id);
	void flushRemovals();

	void Start();
	void Update(float dt);
	void drawAll();
	void updateAll(float dt);
};


template<typename Type,typename... Args>
EntityId SceneObjects::create_Entity(Args&& ... _args)
{
	EntityId id = m_obj_pool.create<Type>(std::forward<Args>(_args)...);
	m_obj_pool.get(id)->SetId(id);
	return id;
}

