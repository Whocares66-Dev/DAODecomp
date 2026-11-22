// The shared header omits two out-of-line member declarations used here.
// Add them at existing declarations without changing either class layout.
#define EndsWith(suffix, count) operator==(const ECString&); bool EndsWith(suffix, count)
#define unk3A unk3A; void* GetBuffer()
#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
#undef unk3A
#undef EndsWith

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl operator_delete(void*);
void __cdecl _invalid_parameter_noinfo();

class TexManager {
public:
    static void PreloadTexture(void* resource, void* data, int size);
};

extern ECBase::ECString g_ddsExtension;

namespace ECResMan {
std::wstring GetFileExtension(std::wstring* path);

class ErfSource : public ResourceSource {
public:
    bool OpenFile();
};
class RIMSource : public ErfSource {
public:
    bool ReadBlock();
    bool Inflate();
    void LoadTextures();
    char padBase[0xe8 - sizeof(ErfSource)];
    char* ptrE8;
    char padEC[0x100 - 0xec];
    int unk100;
    char pad104[0x10c - 0x104];
    unsigned char unk10C;
};
}

class Core : public ECResMan::ResourceMap {
public:
    template<class V> __declspec(noinline) V& InsertedValue(Position& p) {
        return GetValue(p);
    }
};

namespace ECBase {
template<class K, class V>
class ECList : public ECResMan::ResourceMap {
public:
    __declspec(noinline) void Advance(Position& p) { Next(p); }
    __declspec(noinline) void FirstResource(Position& pos) {
    if (empty()) {
        pos.second = false;
        return;
    }
    pos.first = begin();
    pos.second = true;
}
};
    
}
    
// FUNCTION: 0x004CE760
void ECResMan::RIMSource::LoadTextures()
{
    if ((unk10C & 0x10) == 0 || !Lock(false)) return;
    if (OpenFile() == true) {
        if (ReadBlock() == true && Inflate() == true) {
            ResourceMap::Position it;
            typedef ECBase::ECList<std::wstring*, Resource*> ResourceList;
            ResourceList& resources = static_cast<ResourceList&>(map);
            resources.FirstResource(it);
            while (it.second) {
                std::wstring* path = map.GetKey(it);
                _ReadWriteBarrier();
                if (reinterpret_cast<ECBase::ECString&>(GetFileExtension(path)) == g_ddsExtension) {
                    Resource* r = static_cast<Core&>(map).InsertedValue<Resource*>(it);
                    if (r) {
                        void* buf = r->GetBuffer();
                        if (buf) {
                            char* data = ptrE8 - unk100 + *reinterpret_cast<const int*>(&r->pad1C[0x28 - 0x1c]);
                            TexManager::PreloadTexture(buf, data, *reinterpret_cast<const int*>(&r->pad1C[0x30 - 0x1c]));
                        }
                    }
                }
                resources.Advance(it);
            }
        }
        operator_delete(ptrE8);
        ptrE8 = 0;
    }
    Unlock();
}
