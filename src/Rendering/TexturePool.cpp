#include "TexManager/TexturePool.h"
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

template <>
std::vector<TexManager::TexturePool::Spec>::size_type std::vector<TexManager::TexturePool::Spec>::size() const;
template <>
std::vector<TexManager::PoolEntry>& std::map<TexManager::TextureShape, std::vector<TexManager::PoolEntry> >::operator[](
    const TexManager::TextureShape& key);
template <> void std::vector<TexManager::PoolEntry>::push_back(const TexManager::PoolEntry& value);

class DeviceRenderer
{
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual TexManager::Texture* CreateDeviceTexture(int w, int h, int levels, int usage, int format, int pool);
};

// From src/Rendering/0x00849820_TexManager_TexturePool_PreallocateTextures.cpp
// FUNCTION: 0x00849820
void TexManager::TexturePool::PreallocateTextures()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Graphics::GraphicsDriver* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    unsigned i = 0;
    if (specs.size() > 0) {
        int off = 0;
        do {
            Spec* spec;
            if (i < specs.InlineSize())
                spec = &((Spec* volatile&)specs.RawFirstRef())[i];
            else
                spec = &ECBase::ECDynArray<Spec>::s_default;
            unsigned k = 0;
            if (spec->count > 0) {
                do {
                    PoolEntry entry;
                    entry.texture = CreatePooledDeviceTexture(spec, renderer);
                    entry.inUse = true;
                    AddTextureSize(entry.texture);
                    std::vector<PoolEntry>& entries = shapes[*spec];
                    entries.push_back(entry);
                    ++freeCount;
                    ++k;
                } while (k < spec->count);
            }
            off += 24;
            ++i;
        } while (i < specs.size());
    }
}

// From src/Rendering/0x00847830_TexManager_CreatePooledDeviceTexture.cpp
// FUNCTION: 0x00847830
TexManager::Texture* TexManager::TexturePool::CreatePooledDeviceTexture(
    const TexManager::TextureShape* shape, Graphics::GraphicsDriver* renderer)
{
    const int* s = reinterpret_cast<const int*>(shape);
    TexManager::Texture* tex
        = reinterpret_cast<DeviceRenderer*>(renderer)->CreateDeviceTexture(s[0], s[1], s[2], 0, s[3], s[4]);
    if (tex == 0) {
        return 0;
    }
    *(reinterpret_cast<unsigned char*>(tex) + 0x1c) = 1;
    return tex;
}
