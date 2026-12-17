#pragma once
#include <stddef.h>
#include <windows.h>
#include <xmmintrin.h>
#include <vector>
#include "ECBase/ECString.h"
#include "GraphicsStructures/UserParamMap.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/ObjectParams.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"
#include "Gff4/ListReader.h"
namespace Graphics
{
class IBaseObject;
}
namespace Gff4
{
class StructReader;
}

namespace EC
{

class __declspec(align(16)) ModelPlacement
{
  public:
    typedef MeshLightmapRecord LightmapAtlas;

    static Graphics::IBaseObject *CreateObject(ModelPlacement *); // 0x005CC5D0
    ~ModelPlacement();                                            // 0x005CD610
    ModelPlacement();                                             // 0x005CE8A0
    ModelPlacement &operator=(const ModelPlacement &other);       // 0x005CEDD0
    ModelPlacement(const ModelPlacement &);                       // 0x005CEE60
    void ReadLightmapAtlases(Gff4::StructReader *);               // 0x00A29690

    Vector3f position;                             // +0x00
    Quaternion orientation;                        // +0x10
    float scale;                                   // +0x20
    ECBase::ECString defaultAnimation;             // +0x24 (GFF 0xDB0 EnvModelDefaultAnimation)
    ECBase::ECString blendTreeName;                // +0x40 (GFF 0xDB1 EnvModelBlendTreeName)
    UserParamMap overrides;                        // +0x5C
    GraphicsStructures::ObjectParams objectParams; // +0xB0
    unsigned char cutAwayOverride;                 // +0x13C (GFF 0xC25 EnvModelCutAwayOverride)
    unsigned char isProp;                          // +0x13D
};

} // namespace EC
