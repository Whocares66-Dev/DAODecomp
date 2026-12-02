#ifndef INC_GFXSYSTEMFONTRESOURCEKEY_H
#define INC_GFXSYSTEMFONTRESOURCEKEY_H

// The resource key of a system (provider) font: GFxFontResource::CreateFontResourceKey
// (0x0095EBD0) builds it. RTTI: GFxSystemFontResourceKey (vftable 0x00B4CDA8)
// and GFxSystemFontResourceKeyInterface (vftable 0x00B4CDB0, 7 slots).

#include "gfx/GFxFontResource.h"
#include "gfx/GFxResource.h"
#include "gfx/GFxString.h"

class GFxSystemFontResourceKey : public GRefCountBase<GFxSystemFontResourceKey>
{

    GPtr<GFxFontProvider> pFontProvider;
    GFxString FontName;
    UInt CreateFontFlags;

  public:
    GFxSystemFontResourceKey(const char *nameArg, UInt fontFlagsArg, GFxFontProvider *fontProviderArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
        FontName = GFxString(nameArg).ToLower();
        CreateFontFlags = fontFlagsArg & GFxFont::FF_Style_Mask;
        pFontProvider = fontProviderArg;
    }

    // 0x0095EAF0
    bool operator==(GFxSystemFontResourceKey &otherArg) const
    {
        return (FontName == otherArg.FontName && pFontProvider == otherArg.pFontProvider &&
                CreateFontFlags == otherArg.CreateFontFlags);
    }

    size_t GetHashCode() const
    {
        size_t hashCodeVar = GFxString::BernsteinHashFunctionCIS(FontName.ToCStr(), FontName.GetSize());
        return CreateFontFlags ^ hashCodeVar ^ ((size_t)pFontProvider.GetPtr()) ^
               (((size_t)pFontProvider.GetPtr()) >> 7);
    }
};

class GFxSystemFontResourceKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        ((GFxSystemFontResourceKey *)hdataArg)->AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        ((GFxSystemFontResourceKey *)hdataArg)->Release();
    }

    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_None;
    }
    virtual size_t GetHashCode(KeyHandle hdataArg) const
    {
        return ((GFxSystemFontResourceKey *)hdataArg)->GetHashCode();
    }

    virtual bool KeyEquals(KeyHandle hdata, const GFxResourceKey &other);
};

#endif
