#pragma once
#include <stddef.h>
#include <windows.h>
#include <xmmintrin.h>
#include <vector>
#include "ECBase/ECString.h"
#include "EC/ModelPlacementOverrides.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/ObjectParams.h"
#include "Math/VectorUA4f.h"
#include "Gff4/ListReader.h"
namespace Gff4
{
class StructReader;
}

namespace EC
{

struct Block24
{
    float positionX, positionY, positionZ, unkC, orientationX, orientationY, orientationZ, orientationW, scale;
    Block24()
    {
        positionX = 0.0f;
        positionY = 0.0f;
        positionZ = 0.0f;
        orientationX = 0.0f;
        orientationY = 0.0f;
        orientationZ = 0.0f;
        orientationW = 1.0f;
        scale = 1.0f;
    }
    Block24(const Block24 &o)
    {
        positionX = o.positionX;
        positionY = o.positionY;
        positionZ = o.positionZ;
        orientationX = o.orientationX;
        orientationY = o.orientationY;
        orientationZ = o.orientationZ;
        orientationW = o.orientationW;
        scale = o.scale;
    }
};

class __declspec(align(16)) ModelPlacement
{
  public:
    struct LightmapAtlas
    {
        LightmapAtlas(const ECBase::PoolString &n, const void *v, const ECBase::PoolString &p)
            : name(n), vec(v), path(p)
        {
        }
        ECBase::PoolString name;
        Math::VectorUA4f vec;
        ECBase::PoolString path;
    };

    static void *CreateObject(void *);              // 0x005CC5D0
    ~ModelPlacement();                              // 0x005CD610
    ModelPlacement();                               // 0x005CE8A0
    void *operator=(void *);                        // 0x005CEDD0
    ModelPlacement(const ModelPlacement &);         // 0x005CEE60
    void ReadLightmapAtlases(Gff4::StructReader *); // 0x00A29690

    Block24 transform;                             // +0x00
    ECBase::ECString unk24;                        // +0x24
    ECBase::ECString unk40;                        // +0x40
    ModelPlacementOverrides overrides;             // +0x5C
    GraphicsStructures::ObjectParams objectParams; // +0xB0
    unsigned char unk13c;                          // +0x13C
    unsigned char isProp;                          // +0x13D
};

typedef char ModelPlacement_off_unk24[offsetof(ModelPlacement, unk24) == 0x24 ? 1 : -1];
typedef char ModelPlacement_off_unk40[offsetof(ModelPlacement, unk40) == 0x40 ? 1 : -1];
typedef char ModelPlacement_off_overrides[offsetof(ModelPlacement, overrides) == 0x5C ? 1 : -1];
typedef char ModelPlacement_off_objectParams[offsetof(ModelPlacement, objectParams) == 0xB0 ? 1 : -1];
typedef char ModelPlacement_off_unk13c[offsetof(ModelPlacement, unk13c) == 0x13C ? 1 : -1];
typedef char ModelPlacement_off_isProp[offsetof(ModelPlacement, isProp) == 0x13D ? 1 : -1];

} // namespace EC
