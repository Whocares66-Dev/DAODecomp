#pragma once
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "TexManager/TextureManager.h"
#include "EC/PureResourceHelper.h"
namespace Graphics
{
class Texture;
}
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
    virtual bool LoadResource(unsigned char *ddsBytes, unsigned size, Resource *resource, void **outObject,
                              unsigned *outObjectSize);
    virtual void FreeResource(void *holder, unsigned length, Resource *resource);
    virtual bool InPlace();
};
} // namespace TexManager
