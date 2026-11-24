#pragma once
#include "Multithreading/SynchSafePointer.h"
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
    Multithreading::SynchSafePointer<int> MakeTextureHandle(void*, void*, void*, unsigned);
};
class DDSResourceHelper : public EC::PureResourceHelper {
public:
    virtual ~DDSResourceHelper() {}
    virtual bool __stdcall LoadResource(void* ddsBytes, unsigned size, void** outObject, unsigned* outObjectSize);
    virtual void FreeResource(void* holder, unsigned a, unsigned b);
    virtual void vf0C();
};
}


