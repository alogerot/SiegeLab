#include "LevelBuilder.h"
#include "PillarBlock.h"
#include "CubeBlock.h"
#include "DestructionBlock.h"
#include "StandardProjectile.h"
#include "SceneObjects.h"

void LevelBuilder::buildPillarCube(SceneObjects& _s)
{
	_s.create_Entity<PillarBlock>(base_transform_data{ {0.f,1.5f,0.f} }, block_data{ 3,1 });
	_s.create_Entity<CubeBlock>(base_transform_data{ {0.f,3.5f,0.f} }, 1);
}

void LevelBuilder::BuildDestructionCage(SceneObjects& _s, DamageSysteme& _d)
{
	EntityId id = _s.create_Entity<DestructionBlock>(base_transform_data{ {0.f,10,0.f} }, block_data{ 3,1 }, 3);
	_d.AddBlock(id);
	_s.create_Entity<PillarBlock>(base_transform_data{ {0.f,15,0.f} }, block_data{ 1,1 });

	id = _s.create_Entity<DestructionBlock>(base_transform_data{ {0.f,5.f,0.f} }, block_data{ 1,1 }, 9);
	_d.AddBlock(id);
	id = _s.create_Entity<DestructionBlock>(base_transform_data{ {5.f,0.f,0.f} }, block_data{ 3,1 }, 3);
	_d.AddBlock(id);
	id = _s.create_Entity<DestructionBlock>(base_transform_data{ {0.f,0.f,5.f} }, block_data{ 1,3 }, 3);
	_d.AddBlock(id);

	//id = _s.create_Entity<StandardProjectile>(base_transform_data{ {0.f,2.f,0.f} });
}
