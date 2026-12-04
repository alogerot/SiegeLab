#pragma once
#include "Block.h"


class PillarBlock : public Block
{
private:

	


public:
	PillarBlock(BaseTransformData, BlockData);
	void Update(float dt)override;
	void Draw() override;
	void ConfigurePhysics();
};

