#pragma once
// MeshLightmapRecord: one mesh's lightmap, 0x48 bytes, from
// Object::ApplyLightmapRecords 0x00548860 (the walk steps 0x48; it compares
// +0x2C with each mesh node's GetMeshName through ECString::operator==
// 0x004C0DE0, then passes +0's characters to ObjectNodeMesh::OverrideTextures
// and +0x1C to SetLightmapOffsetAndScale).
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

// ModelPlacement::ReadLightmapAtlases builds these records at 0x00A29690.
// The default constructor (0x005730C0) initializes just the two strings.
struct MeshLightmapRecord
{
    MeshLightmapRecord() : offsetScale(Math::VectorUA4f::Uninitialized)
    {
    }
    MeshLightmapRecord(const ECBase::ECString &texture, const Math::VectorUA4f *transform, const ECBase::ECString &mesh)
        : textureName(texture), offsetScale(*transform), meshName(mesh)
    {
    }

    ECBase::ECString textureName; // +0x00
    Math::VectorUA4f offsetScale; // +0x1C
    ECBase::ECString meshName;    // +0x2C
};
