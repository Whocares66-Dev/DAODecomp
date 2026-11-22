#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/ScopedLock.h"
// Keep the SDK string typedef separate from the legacy resource string declaration.
#define wstring VC8WString
#include "std/_Tree/const_iterator.h"
#undef wstring
// Supplement the resource header's missing, independently used declarations.
#define capacity capacity; unsigned find(wchar_t, unsigned) const
#define ReleaseResource LoadRimTextures(); void ReleaseResource
#include "Resources.h"
#undef ReleaseResource
#undef capacity
namespace Renderer { class ScaleformRenderer { public: void RefreshTextureHandles(); }; }
namespace Graphics {
class Texture;
class NativeTexture { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
 virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
 virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
 virtual bool vf50();
}; }
namespace SmartData { class Attribute { public: Graphics::NativeTexture* Get(); }; }
class RefHandle { public: SmartData::Attribute* ptr; unsigned char weak; SmartData::Attribute* Get() const; };
namespace Multithreading {
template<class T> class SynchSafePointer { public: T* object; unsigned char weak; void Release(); ~SynchSafePointer() { Release(); } };
}
namespace Core {
template<class K, class V> class Map {
public:
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i, unsigned count) const {
        if (count == 0) {
            i.valid = false;
        } else {
            i.it = entries.begin();
            i.valid = true;
        }
    }
    __forceinline V const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            if (i.it == entries.end()) i.valid = false;
        }
    }
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}


namespace Eclipse {
class IGraphicsInternal { public:
 virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
 virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
 virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
 virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
 virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
 virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
 virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
 virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
 virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
 virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
 virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
 virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
 virtual void vf48(); virtual void vf49(); virtual Renderer::ScaleformRenderer* GetScaleformRenderer();
 int pad04[0xc4/4]; unsigned char unkC8;
};
}
extern Eclipse::IGraphicsInternal* g_graphics;
extern unsigned DAT_00AF046C;
namespace TexManager {
class TexturePool { public: void RecreateTextures(); };
class TextureManager : public Graphics::IMemoryFootprint { public:
 typedef Core::Map<std::wstring, RefHandle> TextureMap;
 TextureMap map04; int pad34[(0xa0-0x34)/4]; TexturePool* texturePool; int padA4[3]; Multithreading::Mutex mutexB0;
 Multithreading::SynchSafePointer<Graphics::Texture> LoadTextureResource(const std::wstring&, Resources&, const RefHandle&, int);
 void ReloadTextures(bool all);
}; }
// FUNCTION: 0x00846E50
void TexManager::TextureManager::ReloadTextures(bool all)
{
    Multithreading::ScopedLock lock(&mutexB0, true);
    texturePool->RecreateTextures();
    if (g_graphics->unkC8) {
        ECResMan::Manager()->LoadRimTextures();
    }

    const unsigned count = map04.entries.size();
    TextureMap* map = &map04;
    TextureMap::Iterator it;
    for (map->Begin(it, count); it.valid; map04.Next(it)) {
        const RefHandle& handle = map04.Value(it);
        if (handle.ptr && (!all || (handle.Get()->Get() && !handle.Get()->Get()->vf50()))) {
            const std::wstring& name = map04.Key(it);
            std::wstring resourceName(name);
            if (resourceName.find(L'.', 0) == -1u) {
                resourceName.append(L".dds");
            }
            Resources resource = Resources::Find(&resourceName, DAT_00AF046C);
            if (resource.resource) {
                LoadTextureResource(name, resource, handle, 1);
            }
        }
    }

    texturePool->RecreateTextures();
    Eclipse::IGraphicsInternal* graphics = g_graphics;
    if (graphics && graphics->GetScaleformRenderer()) {
        graphics->GetScaleformRenderer()->RefreshTextureHandles();
    }
}
