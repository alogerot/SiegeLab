#include "Canon.h"
#include <raymath.h>

const std::string Canon::getType()
{
	return "Canon";
}

void Canon::draw()
{
	cyclone::Vector3 p = m_body.getPosition();
	Vector3 base_pos{ p.x, p.y, p.z };

	m_model.transform = MatrixRotateY(DEG2RAD * m_launcher->GetYaw());
	DrawModel(m_model, base_pos, 1.0f, BLACK);

	Vector3 pivot{ base_pos.x, base_pos.y + 0.25f, base_pos.z }; 
	Matrix m = MatrixTranslate(0.5f, 0, 0);
	m = MatrixRotateZ(80);
	m = MatrixMultiply(m, MatrixMultiply(MatrixRotateZ(DEG2RAD * m_launcher->GetPitch()),
		MatrixRotateY(DEG2RAD * m_launcher->GetYaw())));
	m = MatrixMultiply(m, MatrixTranslate(pivot.x, pivot.y, pivot.z));

	m_tube_model.transform = m;
	DrawModel(m_tube_model, Vector3{ 0, 0, 0 }, 1.0f, GRAY);
}

Canon::Canon(base_transform_data _b_data, Launcher* _launcher)
{
	m_launcher = _launcher;
	m_model = LoadModelFromMesh(GenMeshCube(0.5, 0.5, 0.5));
	m_tube_model = LoadModelFromMesh(GenMeshCube(0.3, 1, 0.3));
	cyclone::Vector3 pos{ _b_data.position.x, _b_data.position.y, _b_data.position.z };
	cyclone::Vector3 rota{ _b_data.rotation.x, _b_data.rotation.y, _b_data.rotation.z };
	m_body.setPosition(pos);
	m_body.setRotation(rota);
}
