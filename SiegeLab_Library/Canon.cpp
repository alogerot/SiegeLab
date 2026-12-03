#include "Canon.h"
#include <raymath.h>



void Canon::draw()
{
	m_cube_model.transform = MatrixRotateY(DEG2RAD * m_launcher->GetYaw());
	DrawModel(m_cube_model, m_position, 1.0f, BLACK);

	Vector3 pivot{ m_position.x, m_position.y + 0.25f, m_position.z };
	Matrix m = MatrixTranslate(0.5f, 0, 0);
	m = MatrixRotateZ(80);
	m = MatrixMultiply(m, MatrixMultiply(MatrixRotateZ(DEG2RAD * m_launcher->GetPitch()),
		MatrixRotateY(DEG2RAD * m_launcher->GetYaw())));
	m = MatrixMultiply(m, MatrixTranslate(pivot.x, pivot.y, pivot.z));

	m_tube_model.transform = m;
	DrawModel(m_tube_model, Vector3{ 0, 0, 0 }, 1.0f, GRAY);
}

void Canon::setLauncher(Launcher* l)
{
	m_launcher = l;
}


Canon::Canon()
{
}

Canon::Canon(base_transform_data _b_data, Launcher* _launcher)
{
	m_launcher = _launcher;
	m_cube_model = LoadModelFromMesh(GenMeshCube(0.5, 0.5, 0.5));
	m_tube_model = LoadModelFromMesh(GenMeshCube(0.3, 1, 0.3));
	m_position = _b_data.position;

}

Vector3 Canon::getPosition()
{
	return m_position;
}
