#pragma once
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECString.h"

namespace Graphics
{

// A texture parameter fed by a frame-buffer effect. vftable 0x00AF44F4: GetType
// is folded return eight, the other slots are MaterialArtTexture's. 0x6C bytes
// (GetMemoryFootprint 0x00508CF0). SetEffectSource 0x00508D00 assigns both
// names through ECString::operator= 0x004C2AB0.
class MaterialArtEffectTexture : public Graphics::MaterialArtTexture
{
  public:
    virtual ~MaterialArtEffectTexture();                     // 0x00508C80
    virtual void GetMemoryFootprint(int *bytes, int *extra); // 0x00508CF0
    MaterialArtEffectTexture();                              // 0x00508C10
    virtual int GetType()
    {
        return 8;
    }
    void SetEffectSource(const ECBase::ECString *effectName, const ECBase::ECString *resourceName);
    ECBase::ECString effectName;   // +0x34
    ECBase::ECString resourceName; // +0x50
};
} // namespace Graphics
