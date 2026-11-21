#include "Multithreading/Mutex.h"
#include "Graphics/LockedRect.h"
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
void* GetDirectDriver();

}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer();
    int pad0[2];
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace Resource {
void RegisterProcessor(const void* extension, void* processor);
}

class Stub { public: void NoOp_4(int); };
struct RefHandle;

namespace std {
template<class K, class V> class _Tree { public: int pad0[12]; _Tree(Multithreading::SynchSafePointer<int>); ~_Tree(); };
class wstring {
public:
    int pad0[7];
    wstring();
    wstring& operator=(const wstring& o);
    ~wstring();
};
template<class T> class vector {
public:
    int pad0[4];
    void _Tidy();
    vector(int n);
    ~vector() { _Tidy(); }
};
}

extern std::wstring g_ddsExtension;
extern std::wstring g_defaultMissingTextureName;
extern int g_textureQuality;

namespace TexManager {
class DDSResourceHelper {
public:
    virtual ~DDSResourceHelper() {}
};
class TexturePool {
    char pad[0x70];
public:
    TexturePool();
};
class PendingLoads {
    char pad[0x8c];
public:
    PendingLoads();
};

class TextureManager : public Graphics::IMemoryFootprint {
public:
    TextureManager();
    virtual ~TextureManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::_Tree<std::wstring, RefHandle> map04;
    std::_Tree<std::wstring, RefHandle> map34;
    std::vector<Multithreading::SynchSafePointer<int> > vec64;
    unsigned char flag74;
    unsigned char flag75;
    std::wstring str78;
    Multithreading::SynchSafePointer<int> ssp94;
    void* submitResource;
    TexturePool* texturePool;
    PendingLoads* pendingLoads;
    unsigned char unkA8;
    unsigned char flagA9;
    int mipSkip;
    Multithreading::Mutex mutexB0;
};
}

// FUNCTION: 0x008470B0
TexManager::TextureManager::TextureManager()
    : map04(Multithreading::SynchSafePointer<int>(0)), map34(Multithreading::SynchSafePointer<int>(0)),
      vec64(0), flag74(0), flag75(0), ssp94(0), unkA8(1), flagA9(0), mutexB0(true, 0)
{
    mipSkip = g_textureQuality != 0 ? 1 : 2;
    ((General::SafePointer*)&ssp94)->Assign(0);
    str78 = g_defaultMissingTextureName;
    ((Stub*)&mutexB0)->NoOp_4(14);
    DDSResourceHelper* helper = new DDSResourceHelper();
    Resource::RegisterProcessor(&g_ddsExtension, helper);
    texturePool = new TexturePool();
    pendingLoads = new PendingLoads();
    void* d = Graphics::GetDirectDriver();
    typedef void* (__thiscall *Fn6)(void*, int, int, int, int, int, int);
    submitResource = (*(Fn6*)((*(void***)d) + 0x2b))(d, 1, 1, 1, 0, 3, 1);
    struct Rect { int left, top, right, bottom; } rect = {0, 0, 1, 1};
    Graphics::LockedRect locked;
    typedef void (__thiscall *Lock)(void*, int, Rect*, Graphics::LockedRect*, int);
    (*(Lock*)((*(void***)submitResource) + 0x15))(submitResource, 0, &rect, &locked, 0);
    *(int*)locked.bits = 0;
    typedef void (__thiscall *Unlock)(void*, int);
    (*(Unlock*)((*(void***)submitResource) + 0x16))(submitResource, 0);
}

