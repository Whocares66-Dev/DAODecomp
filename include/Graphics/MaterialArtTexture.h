#pragma once
#include "Graphics/MaterialArtParameter.h"
#include "ECBase/ECString.h"

namespace Graphics
{

// vftable 0x00AF5060, 10 slots: GetType is folded return zero; slot 9
// HasSameStage 0x0050F130. 0x34 bytes (GetMemoryFootprint 0x0050F160).
// SetSamplerName 0x0050F3B0 assigns ECString::ToNarrow's pool char string
// through that string's assign 0x004C1670.
class MaterialArtTexture : public MaterialArtParameter
{
  public:
    MaterialArtTexture();
    virtual ~MaterialArtTexture();
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual int GetType();
    virtual void SetStage(unsigned short stage);
    virtual void SetSamplerName(ECBase::ECString *name);
    virtual void SetDefault(ECBase::ECString *textureName);
    virtual bool Validate();
    virtual bool HasSameStage(Graphics::MaterialArtTexture *other);
    ECBase::ECString *GetDefaultName();
    unsigned short GetStage();
    ECBase::PoolCharString *GetSamplerName(); // folded getter at 0x00920030

    unsigned short stage;               // +0x10, 0xFFFF when unset
    ECBase::PoolCharString samplerName; // +0x14
    int defaultId;                      // +0x30, MaterialParameterNames id, s_invalidId when unset
    static int s_invalidId;
};

} // namespace Graphics
