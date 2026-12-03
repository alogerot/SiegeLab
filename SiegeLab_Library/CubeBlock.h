#pragma once
#include "Block.h"

class CubeBlock : public Block
{
private:




public:
	CubeBlock(base_transform_data = Vector3{0,0,0}, float _size = 1);
	void draw() override;
	void Destroy()override;
	void Update(float dt)override {};
	void configurePhysics();
};


