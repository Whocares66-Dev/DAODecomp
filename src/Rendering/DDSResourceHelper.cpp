#include "../../include/TexManager/DDSResourceHelper.h"
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

namespace ECMemory {
void operator_delete(void* p);
}

void* operator_new(unsigned int size);

void operator_delete(void* p);

namespace Multithreading {
template<> struct SynchSafePointer<int> : public ResourceHandle {
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

struct GraphicsObj {
    char pad[0xc8];
    unsigned char flag;
};

extern GraphicsObj* g_graphics;

// From src/Rendering/0x008455E0_TexManager_DDSResourceHelper_FreeResource.cpp
// FUNCTION: 0x008455E0
void TexManager::DDSResourceHelper::FreeResource(void* holder, unsigned a, unsigned b) {
    if (holder != 0) {
        reinterpret_cast<Multithreading::SynchSafePointer<int>*>(holder)->Release();
        ECMemory::operator_delete(holder);
    }
}

// From src/Rendering/0x00847670_TexManager_DDSResourceHelper_LoadResource.cpp
// FUNCTION: 0x00847670
bool __stdcall TexManager::DDSResourceHelper::LoadResource(void* ddsBytes, unsigned size, void** outObject, unsigned* outObjectSize)
{
    unsigned char bl = g_graphics->flag;
    Multithreading::SynchSafePointer<int>* h = new Multithreading::SynchSafePointer<int>(0);
    h->ResourceHandle::operator=(TexManager::TextureManager::Get()->MakeTextureHandle(this, ddsBytes, 0, bl == 0));
    if (h->target != 0) {
        *outObject = h;
        *outObjectSize = 8;
        return true;
    }
    delete h;
    return false;
}


TexManager::DDSResourceHelper* CreateDDSResourceHelper() { return new TexManager::DDSResourceHelper(); }


