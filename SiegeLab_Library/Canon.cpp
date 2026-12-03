#include "Canon.h"
#include <raymath.h>


Canon::Canon()
{
}

Canon::Canon(BaseTransformData _b_data, Launcher* _launcher)
{
    m_launcher = _launcher;
    m_cube_model = LoadModelFromMesh(GenMeshCube(0.5, 0.5, 0.5));
    m_tube_model = LoadModelFromMesh(GenMeshCube(0.3, 1, 0.3));
    m_position = _b_data.position;
}

void Canon::Draw()
{
    m_cube_model.transform = MatrixRotateY(DEG2RAD * m_launcher->GetYaw());
    DrawModel(m_cube_model, m_position, 1.0f, BLACK);

    Vector3 pivot{ m_position.x, m_position.y + 0.25f, m_position.z };
    Matrix tube_transform = MatrixTranslate(0.5f, 0, 0);
    tube_transform = MatrixRotateZ(80);
    Matrix rotation = MatrixMultiply(
        MatrixRotateZ(DEG2RAD * m_launcher->GetPitch()),
        MatrixRotateY(DEG2RAD * m_launcher->GetYaw()));
    tube_transform = MatrixMultiply(tube_transform, rotation);
    tube_transform = MatrixMultiply(
        tube_transform, MatrixTranslate(pivot.x, pivot.y, pivot.z));

    m_tube_model.transform = tube_transform;
    DrawModel(m_tube_model, Vector3{ 0.f, 0.f, 0.f }, 1.0f, GRAY);
}

void Canon::SetLauncher(Launcher* _launcher)
{
    m_launcher = _launcher;
}

Vector3 Canon::GetPosition() const
{
    return m_position;
}

