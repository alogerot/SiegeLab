#pragma once
#include "Launcher.h"


class Canon
{
public:
	Canon();
	Canon(BaseTransformData _b_data, Launcher* _launcher);

	void      Draw();
	void      SetLauncher(Launcher* _launcher);
	Vector3   GetPosition() const;

private:
	Vector3   m_position = { 0.f, 0.f, 0.f };
	Model     m_cube_model;
	Model     m_tube_model;
	Launcher* m_launcher = nullptr;
};

