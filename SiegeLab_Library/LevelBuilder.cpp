#include "LevelBuilder.h"
#include "PillarBlock.h"
#include "CubeBlock.h"
#include "SceneObjects.h"

void LevelBuilder::buildPillarCube(SceneObjects& _s)
{
	_s.CreateEntity<PillarBlock>(BaseTransformData{ {0.f,1.5f,0.f} }, BlockData{ 3,1 });
	_s.CreateEntity<CubeBlock>(BaseTransformData{ {0.f,3.5f,0.f} }, 1);
}
