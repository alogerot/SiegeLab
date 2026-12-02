#pragma once
#include "Launcher.h"


class Canon
{
private:

	Vector3 m_position;
	Model m_cube_model;
	Model m_tube_model;
	Launcher* m_launcher;

public:


	void Draw();
	void SetLauncher(Launcher* _l);
	Canon();
	Canon(BaseTransformData, Launcher* _launcher);
	Vector3 GetPosition();
};

