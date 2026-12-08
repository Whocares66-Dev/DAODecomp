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
namespace Graphics { class IBaseObject; }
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
    typedef MeshLightmapRecord LightmapAtlas;

    static Graphics::IBaseObject *CreateObject(ModelPlacement *);                      // 0x005CC5D0
    ~ModelPlacement();                                      // 0x005CD610
    ModelPlacement();                                       // 0x005CE8A0
    ModelPlacement &operator=(const ModelPlacement &other); // 0x005CEDD0
    ModelPlacement(const ModelPlacement &);                 // 0x005CEE60
    void ReadLightmapAtlases(Gff4::StructReader *);         // 0x00A29690

    Block24 transform;                             // +0x00
    ECBase::ECString defaultAnimation;             // +0x24 (GFF 0xDB0 EnvModelDefaultAnimation)
    ECBase::ECString blendTreeName;                // +0x40 (GFF 0xDB1 EnvModelBlendTreeName)
    ModelPlacementOverrides overrides;             // +0x5C
    GraphicsStructures::ObjectParams objectParams; // +0xB0
    unsigned char cutAwayOverride;                 // +0x13C (GFF 0xC25 EnvModelCutAwayOverride)
    unsigned char isProp;                          // +0x13D
};

typedef char ModelPlacement_off_defaultAnimation[offsetof(ModelPlacement, defaultAnimation) == 0x24 ? 1 : -1];
typedef char ModelPlacement_off_blendTreeName[offsetof(ModelPlacement, blendTreeName) == 0x40 ? 1 : -1];
typedef char ModelPlacement_off_overrides[offsetof(ModelPlacement, overrides) == 0x5C ? 1 : -1];
typedef char ModelPlacement_off_objectParams[offsetof(ModelPlacement, objectParams) == 0xB0 ? 1 : -1];
typedef char ModelPlacement_off_cutAwayOverride[offsetof(ModelPlacement, cutAwayOverride) == 0x13C ? 1 : -1];
typedef char ModelPlacement_off_isProp[offsetof(ModelPlacement, isProp) == 0x13D ? 1 : -1];

} // namespace EC
