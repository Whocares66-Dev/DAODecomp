#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/ScopedLock.h"
// Local declarations include methods not yet exposed by Resources.h (find and LoadRimTextures).
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { public:
 unsigned unk0; wchar_t buffer[8]; unsigned size, capacity;
 wstring(const wstring&); ~wstring();
 unsigned find(wchar_t, unsigned) const;
 wstring& append(const wchar_t*);
};
}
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
namespace ECResMan { class ResMan { public: void LoadRimTextures(); }; ResMan* __cdecl Manager(); }
class Resource;
class Resources { public: Resource* resource; static Resources Find(void*, unsigned); void Release(); ~Resources() { Release(); } };
namespace std {
template<class T> struct less;
template<class T> class allocator;
template<class K, class V> struct pair;
template<class K, class V, class Compare, class Allocator, bool Multi>
struct _Tmap_traits {
    typedef K key_type;
    typedef V mapped_type;
};

template<class Traits> class _Tree {
public:
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        typename Traits::key_type key;
        typename Traits::mapped_type second;
        unsigned char color,isNil;
    };
    class const_iterator {
    public:
        __forceinline const_iterator() : owner(0), ptr(0) {}
        __forceinline const_iterator(const _Tree* c, _Node* p) : owner(c), ptr(p) {}
        __declspec(noalias) void _Inc();
        __forceinline _Node* operator->() const {
            const _Tree* c = owner;
            _Node* p = ptr;
            if (!c) _invalid_parameter_noinfo();
            if (p == c->head) _invalid_parameter_noinfo();
            return p;
        }
        __forceinline bool operator==(const const_iterator& other) const {
            const _Tree* c = owner;
            _Node* end = other.ptr;
            if (!c) _invalid_parameter_noinfo();
            else if (c != other.owner) _invalid_parameter_noinfo();
            return ptr == end;
        }
        const _Tree* owner;
        _Node* ptr;
    };
    __forceinline _Node*& _Lmost() const { return head->left; }
    __forceinline const_iterator begin() const { return const_iterator(this, _Lmost()); }
    __forceinline const_iterator end() const { return const_iterator(this, head); }
    int unk0;
    _Node* head;
    unsigned count;
};

template<class K, class V>
class map : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> > {};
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
        return i.valid ? i.it->key : defaultKey;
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

    const unsigned count = map04.entries.count;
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
