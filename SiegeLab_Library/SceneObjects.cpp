#include "SceneObjects.h"
#include "Canon.h"

SceneObjects::SceneObjects()
{

}

void SceneObjects::setupCanon(Launcher* _launcher)
{
    m_canon_model = new Canon({ { -4,2,0} }, _launcher);
}

GameEntity* SceneObjects::get(EntityId _id)
{
    return m_obj_pool.get(_id);
}

Canon* SceneObjects::getCanon()
{
    return m_canon_model;
}

void SceneObjects::requestRemove(EntityId _id)
{
    if(world)
        world->UnregisterObject(_id);
    GameEntity* entity = m_obj_pool.get(_id);
    if(entity)
        entity->Destroy();
    m_obj_pool.destroy(_id);
}

void SceneObjects::flushRemovals()
{
    
	m_obj_pool.clear();
}

void SceneObjects::Start()
{
    m_obj_pool.RegisterPhysics(world);
}

void SceneObjects::Update(float dt)
{
    m_obj_pool.Update(dt);
}

void SceneObjects::drawAll()
{
    m_canon_model->draw();
    m_obj_pool.draw();
}

void SceneObjects::updateAll(float dt)
{
    m_obj_pool.update(dt);
}
