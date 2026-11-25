#pragma once
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
namespace Graphics { class Texture; }
namespace EC {
class PureResourceHelper {
public:
    virtual ~PureResourceHelper() {}
    virtual bool __stdcall LoadResource(void*, unsigned, void**, unsigned*) = 0;
    virtual void FreeResource(void*, unsigned, unsigned) = 0;
    virtual void vf0C() {}
};
}
namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();  // 0x008472C0
    // 0x00845D80: the texture by name, by value (the hidden slot pushed first); ret 0xC (CCArea::SetCurrent 0x00688216:
    // the name, 1, 0; GUI::ScaleformManager::PreloadSharedAtlases 0x00518060 the same)
    Multithreading::SynchSafePointer<Graphics::Texture> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
    // 0x008456D0: thiscall (ecx unread), five stack words, ret 0x14, returns the result slot. Two views of the one function:
    // the callers see a by-value result (the hidden slot is pushed first, and a temporary's cleanup follows the call, which
    // an explicit slot cannot reproduce); the definition writes the slot itself.
    Multithreading::SynchSafePointer<int> MakeTextureHandle(const void* ddsData, int size, void* existingHandle, int flag);
    void* MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag);
};
// the named texture's size in pixels; cdecl, the name by address (CCArea::SetCurrent 0x00688248 / 0x00688252)
int __cdecl GetTextureWidth(const ECBase::ECString& name);  // 0x008474F0
int __cdecl GetTextureHeight(const ECBase::ECString& name);  // 0x008475B0
class DDSResourceHelper : public EC::PureResourceHelper {
public:
    virtual ~DDSResourceHelper() {}
    virtual bool __stdcall LoadResource(void* ddsBytes, unsigned size, void** outObject, unsigned* outObjectSize);
    virtual void FreeResource(void* holder, unsigned a, unsigned b);
    virtual void vf0C();
};
}


