#pragma once
#include "Multithreading/SynchSafePointer.h"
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
    static TextureManager* Get();
    // 0x008456D0: thiscall (ecx unread), five stack words, ret 0x14, returns the result slot. Two views of the one function:
    // the callers see a by-value result (the hidden slot is pushed first, and a temporary's cleanup follows the call, which
    // an explicit slot cannot reproduce); the definition writes the slot itself.
    Multithreading::SynchSafePointer<int> MakeTextureHandle(const void* ddsData, int size, void* existingHandle, int flag);
    void* MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag);
};
class DDSResourceHelper : public EC::PureResourceHelper {
public:
    virtual ~DDSResourceHelper() {}
    virtual bool __stdcall LoadResource(void* ddsBytes, unsigned size, void** outObject, unsigned* outObjectSize);
    virtual void FreeResource(void* holder, unsigned a, unsigned b);
    virtual void vf0C();
};
}


