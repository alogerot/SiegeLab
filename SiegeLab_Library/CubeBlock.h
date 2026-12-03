#pragma once
#include "Block.h"

class CubeBlock : public Block
{
public:
	CubeBlock(BaseTransformData = Vector3{0,0,0}, float _size = 1);
	void Draw() override;
	void Destroy()override;
	void Update(float dt)override {};
	void ConfigurePhysics();
};


