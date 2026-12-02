#pragma once
#include "Block.h"


class PillarBlock : public Block
{
private:

	


public:
	PillarBlock(BaseTransformData = {{0,0,0}}, BlockData _data = {3,1});
	void Draw() override;
	void configurePhysics();
};

