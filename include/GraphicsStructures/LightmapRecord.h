#pragma once
// GraphicsStructures::LightmapRecord: one mesh's lightmap, 0x48 bytes, from
// Object::ApplyLightmapRecords 0x00548860 (the walk steps 0x48; it compares
// +0x2C with each mesh node's GetMeshName through ECString::operator==
// 0x004C0DE0, then passes +0's characters to ObjectNodeMesh::OverrideTextures
// and +0x1C to SetLightmapOffsetAndScale).
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

namespace GraphicsStructures
{
struct LightmapRecord
{
    ECBase::ECString textureName; // +0x00
    Math::VectorUA4f offsetScale; // +0x1C
    ECBase::ECString meshName;    // +0x2C
};
} // namespace GraphicsStructures