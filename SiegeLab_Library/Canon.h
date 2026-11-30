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


	void draw();
	void setLauncher(Launcher* l);
	Canon();
	Canon(base_transform_data, Launcher* _launcher);
	Vector3 getPosition();
};

