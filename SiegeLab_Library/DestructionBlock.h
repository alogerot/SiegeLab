#pragma once
#include "Block.h"
class DestructionBlock : public Block
{
public:
	cyclone::real breakThreshold;
	DestructionBlock(BaseTransformData _b_data, BlockData _data, cyclone::real _breakThreshold);
	void Update(float dt)override;
	void Draw() override;
	void ConfigurePhysics();
};

