#pragma once
#include <cyclone/core.h>
#include <raylib.h>
#include "InputManager.h"


class ICameraController
{

protected:


public:

	virtual void Update(InputManager* _input, float _dt, Camera3D& _camera) = 0;
	virtual const Camera GetCamera() = 0;
	virtual void Reset() = 0;
};

