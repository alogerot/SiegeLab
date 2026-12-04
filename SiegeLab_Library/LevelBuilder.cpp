#include "LevelBuilder.h"
#include "PillarBlock.h"
#include "CubeBlock.h"
#include "DestructionBlock.h"
#include "StandardProjectile.h"
#include "SceneObjects.h"

void LevelBuilder::buildPillarCube(SceneObjects& _s, DamageSysteme& _d)
{
	_s.CreateEntity<PillarBlock>(BaseTransformData{ {0.f,1.5f,0.f} }, BlockData{ 3,1 });
	_s.CreateEntity<CubeBlock>(BaseTransformData{ {0.f,3.5f,0.f} }, 1);
	EntityId id = _s.CreateEntity<DestructionBlock>(BaseTransformData{ {4.f,0.f,0.f} }, BlockData{ 3,1 }, 3);
	_d.AddBlock(id);
}

void LevelBuilder::BuildDestructionCage(SceneObjects& _s, DamageSysteme& _d)
{
	EntityId id = _s.CreateEntity<DestructionBlock>(BaseTransformData{ {0.f,10,0.f} }, BlockData{ 3,1 }, 3);
	_d.AddBlock(id);
	_s.CreateEntity<PillarBlock>(BaseTransformData{ {0.f,15,0.f} }, BlockData{ 1,1 });

	id = _s.CreateEntity<DestructionBlock>(BaseTransformData{ {0.f,5.f,0.f} }, BlockData{ 1,1 }, 9);
	_d.AddBlock(id);
	id = _s.CreateEntity<DestructionBlock>(BaseTransformData{ {5.f,0.f,0.f} }, BlockData{ 3,1 }, 3);
	_d.AddBlock(id);
	id = _s.CreateEntity<DestructionBlock>(BaseTransformData{ {0.f,0.f,5.f} }, BlockData{ 1,3 }, 3);
	_d.AddBlock(id);

	//id = _s.create_Entity<StandardProjectile>(base_transform_data{ {0.f,2.f,0.f} });
}
