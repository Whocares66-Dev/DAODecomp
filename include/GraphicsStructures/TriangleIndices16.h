#pragma once

namespace GraphicsStructures
{
// Three 16-bit vertex indices (6 bytes: SpawnVolumeMesh::GetTriangle 0x00560490
// strides by 6).
struct TriangleIndices16
{
    unsigned short i0;
    unsigned short i1;
    unsigned short i2;
};
} // namespace GraphicsStructures
