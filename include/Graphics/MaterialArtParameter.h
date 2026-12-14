#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace ECBase
{
class ECString;
}

namespace Graphics
{

// An artist-set material parameter. vftable 0x00AF4FD8, 9 slots: the destructor
// (folded with IMemoryFootprint's), GetMemoryFootprint and GetType pure, five
// setters that are no-ops in the base (folded no-op (ret 4), ret 4), Validate
// 0x0050F2A0. 0x10 bytes: the constructor 0x0050F250 stores hasDefault = false,
// nameId = 0, valid = true. Subclasses (one source file with this class,
// 0x0050F070..0x0050F670): MaterialArtTexture (GetType 0), MaterialArtFloat
// (1), MaterialArtVector4f (2 or 3), MaterialArtMatrix4x4f (5);
// MaterialArtEffectTexture (8).
class MaterialArtParameter : public IMemoryFootprint
{
  public:
    MaterialArtParameter();
    virtual ~MaterialArtParameter()
    {
    }
    virtual int GetType() = 0;
    virtual void SetStage(unsigned short stage);
    virtual void SetSamplerName(ECBase::ECString *name); // an ECString*
    virtual void SetDefault(ECBase::ECString *text);     // an ECString*
    virtual void SetMin(ECBase::ECString *text);
    virtual void SetMax(ECBase::ECString *text);
    virtual bool Validate();
    void SetName(ECBase::ECString *name); // 0x0050F070: MaterialParameterNames' id for the name
    ECBase::ECString *GetName();          // 0x0050F090
    // Out of line, `mov al,[ecx+4]; ret`, at 0x004ECF60 (the library's
    // MaterialArtParameter::IsDefault, folded with G2DA::IsLoaded): whether a
    // default was read (MaterialObject::ApplyParamDefaults 0x005028C0 calls it).
    bool IsDefault();
    bool IsValid(); // 0x00838210 (folded get byte 0xC)

    bool hasDefault;     // +0x04: set once a default is read
    unsigned int nameId; // +0x08
    bool valid;          // +0x0C
};

} // namespace Graphics
