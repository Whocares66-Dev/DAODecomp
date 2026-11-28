#pragma once

namespace GraphicsStructures
{
// Three 16-bit vertex indices (6 bytes: SpawnVolumeMesh::GetTriangle 0x00560490
// strides by 6).
struct TriangleIndices16
{
    unsigned short unk0;
    unsigned short unk2;
    unsigned short unk4;
};
} // namespace GraphicsStructures
