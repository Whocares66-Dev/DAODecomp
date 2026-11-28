// The shared resource header omits this out-of-line member declaration.
#include "ECResMan/ResourceSource.h" // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();

namespace TexManager
{
void PreloadTexture(void *resource, void *data, int size);
}

extern ECBase::ECString g_ddsExtension;

namespace ECResMan
{
ECBase::ECString GetFileExtension(ECBase::ECString *path);

class ErfSource : public ResourceSource
{
  public:
    bool OpenFile();
};
class RIMSource : public ErfSource
{
  public:
    bool ReadBlock();
    bool Inflate();
    void LoadTextures();
    char padBase[0xe8 - sizeof(ErfSource)];
    char *ptrE8;
    char padEC[0x100 - 0xec];
    int unk100;
    char pad104[0x10c - 0x104];
    unsigned char unk10C;
};
} // namespace ECResMan

class Core : public ECResMan::ResourceMap
{
  public:
    template <class V> __declspec(noinline) V &InsertedValue(Cursor &p)
    {
        return GetValue(p);
    }
};

namespace ECBase
{
template <class K, class V> class ECList : public ECResMan::ResourceMap
{
  public:
    __declspec(noinline) void Advance(Cursor &p)
    {
        Next(p);
    }
    __declspec(noinline) void FirstResource(Cursor &pos)
    {
        if (empty())
        {
            pos.second = false;
            return;
        }
        pos.first = begin();
        pos.second = true;
    }
};

} // namespace ECBase

// FUNCTION: 0x004CE760
void ECResMan::RIMSource::LoadTextures()
{
    if ((unk10C & 0x10) == 0 || !Lock(false))
        return;
    if (OpenFile() == true)
    {
        if (ReadBlock() == true && Inflate() == true)
        {
            ResourceMap::Cursor it;
            typedef ECBase::ECList<ECBase::ECString *, Resource *> ResourceList;
            ResourceList &resources = static_cast<ResourceList &>(map);
            resources.FirstResource(it);
            while (it.second)
            {
                ECBase::ECString *path = map.GetKey(it);
                _ReadWriteBarrier();
                if (GetFileExtension(path) == g_ddsExtension)
                {
                    Resource *r = static_cast<Core &>(map).InsertedValue<Resource *>(it);
                    if (r)
                    {
                        void *buf = r->GetBuffer();
                        if (buf)
                        {
                            char *data = ptrE8 - unk100 + (int)r->offset;
                            TexManager::PreloadTexture(buf, data, (int)r->length);
                        }
                    }
                }
                resources.Advance(it);
            }
        }
        ::operator delete(ptrE8);
        ptrE8 = 0;
    }
    Unlock();
}
