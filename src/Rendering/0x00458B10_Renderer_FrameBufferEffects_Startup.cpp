#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> class vector {
public:
    int pad0[4];
    vector(unsigned int n);
};
class wstring {
public:
    int p0;
    wchar_t* ptr;
    int p8[3];
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {

template<class T> class SynchSafePointer {
public:
    T* p;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    void Resize(unsigned int n);
    static T s_default[5];
};

namespace Graphics {
class RenderTarget {
public:
    int pad0[2];
    float f8;
    float fC;
};

class Driver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual RenderTarget* vfD0(int a, int b);
};
}

namespace SmartData {
class TokenData {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10();
    virtual void vf14(std::wstring* out, unsigned int token);
};
class TokenManager {
public:
    int pad0;
    TokenData data4;
    void SetObject(unsigned int token, void* obj);
    static TokenManager* Get();
};
}

class ResourceHandle;

namespace TexManager {
class TextureManager {
public:
    ResourceHandle Load(void* name, int flags, unsigned char allowAsync);
    static TextureManager* Get();
};
}

class ResourceHandle {
public:
    Multithreading::SynchSafePointer<int> ptr;
    int unk4;
    ResourceHandle& operator=(const ResourceHandle& p);
};

extern Multithreading::Mutex g_renderTargetMutex;
extern Graphics::RenderTarget* g_mainRenderTarget;
extern unsigned char g_frameEffectsEnabled;

namespace Renderer {
extern ResourceHandle g_defaultColorCurveTexture;
extern FixedArray<unsigned int> s_boundTargets;
extern std::vector<unsigned int>* s_pendingFBEffectRequests;

class FrameBufferEffects {
public:
    static unsigned char s_started;
    static Graphics::Driver* s_driver;
    static void Startup(void* device, void* initialEffects);
    static void CreatePreallocatedResource();
};

void __cdecl LoadFBEffectFileByName(void* fileName);
void __cdecl CreateFullScreenQuad();
}

unsigned int Crc32Wide(void* data, int length);

// FUNCTION: 0x00458B10
void Renderer::FrameBufferEffects::Startup(void* device, void* initialEffects)
{
    static int s_smartObject;
    if (s_started == 0) {
        s_driver = (Graphics::Driver*)device;
        g_renderTargetMutex.Lock(-1);
        s_boundTargets.Resize(5);
        Graphics::RenderTarget** slot = s_boundTargets.count <= 0 ? FixedArray<Graphics::RenderTarget*>::s_default : (Graphics::RenderTarget**)s_boundTargets.data;
        *slot = 0;
        slot = s_boundTargets.count <= 1 ? FixedArray<Graphics::RenderTarget*>::s_default : (Graphics::RenderTarget**)s_boundTargets.data + 1;
        *slot = 0;
        slot = s_boundTargets.count <= 2 ? FixedArray<Graphics::RenderTarget*>::s_default : (Graphics::RenderTarget**)s_boundTargets.data + 2;
        *slot = 0;
        slot = s_boundTargets.count <= 3 ? FixedArray<Graphics::RenderTarget*>::s_default : (Graphics::RenderTarget**)s_boundTargets.data + 3;
        *slot = 0;
        slot = s_boundTargets.count <= 4 ? FixedArray<Graphics::RenderTarget*>::s_default : (Graphics::RenderTarget**)s_boundTargets.data + 4;
        *slot = 0;
        g_renderTargetMutex.Unlock();

        g_mainRenderTarget = s_driver->vfD0(0, 1);
        g_mainRenderTarget->f8 = 1.0f;
        g_mainRenderTarget->fC = 1.0f;

        CreatePreallocatedResource();
        s_pendingFBEffectRequests = new std::vector<unsigned int>(0);

        CreateFullScreenQuad();

        {
            std::wstring name(L"FrameBuffer");
            SmartData::TokenManager* tm = SmartData::TokenManager::Get();
            unsigned int crc = Crc32Wide(name.capacity >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
            tm->SetObject(crc, &s_smartObject);
            tm->data4.vf14(&name, crc);
        }

        LoadFBEffectFileByName(initialEffects);
        {
            std::wstring defName(L"da_defaultcc");
            g_defaultColorCurveTexture = TexManager::TextureManager::Get()->Load(&defName, 1, 0);
        }
        s_started = 1;
        g_frameEffectsEnabled = 1;
    }
}

