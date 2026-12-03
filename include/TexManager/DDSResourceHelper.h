#pragma once
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "TexManager/TextureManager.h"
namespace Graphics
{
class Texture;
}
namespace EC
{
class PureResourceHelper
{
  public:
    virtual ~PureResourceHelper()
    {
    }
    virtual bool __stdcall LoadResource(void *, unsigned, void **, unsigned *) = 0;
    virtual void FreeResource(void *, unsigned, unsigned) = 0;
    // whether the loaded object replaces the file's bytes in place (Resource's processor slot 3): yes here
    // (vftable 0x00B2B290 holds Stub::ReturnTrue 0x004137C0); DDSResourceHelper's says no (Stub::ReturnFalse)
    virtual bool InPlace()
    {
        return true;
    }
};
} // namespace EC
namespace TexManager
{
// the named texture's size in pixels; cdecl, the name by address
// (CCArea::SetCurrent 0x00688248 / 0x00688252)
int __cdecl GetTextureWidth(const ECBase::ECString &name);  // 0x008474F0
int __cdecl GetTextureHeight(const ECBase::ECString &name); // 0x008475B0
class DDSResourceHelper : public EC::PureResourceHelper
{
  public:
    virtual ~DDSResourceHelper()
    {
    }
    virtual bool __stdcall LoadResource(void *ddsBytes, unsigned size, void **outObject, unsigned *outObjectSize);
    virtual void FreeResource(void *holder, unsigned a, unsigned b);
    virtual bool InPlace();
};
} // namespace TexManager
