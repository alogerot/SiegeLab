#pragma once
#include "ObjectPool.h"
#include "GameEntity.h"



class Launcher;
class Canon;

class SceneObjects
{
	ObjectPool<GameEntity, 100> m_obj_pool;
	Canon* m_canon_model;

public:

	SceneObjects();
	template<typename Type, typename... Args>
	EntityId create_Entity(Args&& ... _args);
	void setupCanon(Launcher* _launcher);
	GameEntity* get(EntityId _id);
	Canon* getCanon();
	void requestRemove(EntityId _id);
	void flushRemovals();

	void drawAll();
	void updateAll(float dt);
};


template<typename Type,typename... Args>
EntityId SceneObjects::create_Entity(Args&& ... _args)
{
	return m_obj_pool.create<Type>(std::forward<Args>(_args)...);
}

