#pragma once
#include "Block.h"

class CubeBlock : public Block
{
public:
    CubeBlock(
        BaseTransformData _b_data = Vector3{ 0.f, 0.f, 0.f }, float _size = 1);

    void Draw() override;
    void ConfigurePhysics();
};


