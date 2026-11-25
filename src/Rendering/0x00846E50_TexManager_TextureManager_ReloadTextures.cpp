#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/ScopedLock.h"
// Keep the SDK string typedef separate from the legacy resource string declaration.
#include <map>
#include <string>
// Supplement the resource header's missing, independently used declarations.
#define capacity capacity; unsigned find(wchar_t, unsigned) const
#define ReleaseResource LoadRimTextures(); void ReleaseResource
#include "Resources.h"
#include "Multithreading/SynchSafePointer.h"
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


#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;
extern unsigned DAT_00AF046C;
namespace TexManager {
class TexturePool { public: void RecreateTextures(); };
class TextureManager : public Graphics::IMemoryFootprint { public:
 typedef Core::Map<ECBase::ECString, RefHandle> TextureMap;
 TextureMap map04; int pad34[(0xa0-0x34)/4]; TexturePool* texturePool; int padA4[3]; Multithreading::Mutex mutexB0;
 Multithreading::SynchSafePointer<Graphics::Texture> LoadTextureResource(const ECBase::ECString&, Resources&, const RefHandle&, int);
 void ReloadTextures(bool all);
}; }
// FUNCTION: 0x00846E50
void TexManager::TextureManager::ReloadTextures(bool all)
{
    Multithreading::ScopedLock lock(&mutexB0, true);
    texturePool->RecreateTextures();
    if (g_graphics->f_c8) {
        ECResMan::Manager()->LoadRimTextures();
    }

    const unsigned count = map04.entries.size();
    TextureMap* map = &map04;
    TextureMap::Iterator it;
    for (map->Begin(it, count); it.valid; map04.Next(it)) {
        const RefHandle& handle = map04.Value(it);
        if (handle.ptr && (!all || (handle.Get()->Get() && !handle.Get()->Get()->vf50()))) {
            const ECBase::ECString& name = map04.Key(it);
            ECBase::ECString resourceName(name);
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
