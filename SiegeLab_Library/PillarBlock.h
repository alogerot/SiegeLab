#pragma once
#include "Block.h"


class PillarBlock : public Block
{
private:

	


public:
	PillarBlock(base_transform_data = base_transform_data{{0,0,0}}, block_data _data = block_data{3,1});
	void draw() override;
	void configurePhysics();
};

