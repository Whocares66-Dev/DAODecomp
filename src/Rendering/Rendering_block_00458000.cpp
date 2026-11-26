#include "EclipseGame.h"
#include <vector>
#include <windows.h>
#include "Console/Console.h"

namespace Eclipse {
struct IGraphicsInternal {
    void WaitForRenderThread();
};
}



namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void SetMipSkip(int mipSkip);
    void ReloadTextures(bool all);
};
}

extern Eclipse::IGraphicsInternal* g_graphics;
extern unsigned char g_textureManagerCreated;
extern int g_textureQuality;

class ClientOptionsSub {
public:
    virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
    virtual void slot4();  virtual void slot5();  virtual void slot6();  virtual void slot7();
    virtual void slot8();  virtual void slot9();  virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(int value);
};

class CClientOptions {
public:
    char pad0[0x4F0];
    ClientOptionsSub sub4F0;   // 0x4F0
    char pad1[0x500 - 0x4F0 - 4];
    ClientOptionsSub sub500;   // 0x500
};

extern CClientOptions* g_ClientOptions;
extern unsigned char g_lowEndHardwareMode;

void SetGraphicsDetailLevel(int level);

namespace Renderer {
void SetLowEndHardwareMode(bool low_end);
}

namespace Renderer {

class Obj {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void Unk2(int arg);
};

class Stub {
public:
    int unk0;
    Obj* GetDword_0x0();
};

class Renderer {
public:
    int pad0[5];
    Stub r14;
    int pad1[2];
    Stub r20;
    void CollectResourceFootprint(int arg);
};

}

namespace Renderer {
class ShaderParameter {
public:
    ShaderParameter() { f1(pad0); f2(pad0); f3(pad0); f4(pad0); f5(pad0); f6(pad0); f7(pad0); f8(pad0); }
    static void f1(int*); static void f2(int*); static void f3(int*); static void f4(int*);
    static void f5(int*); static void f6(int*); static void f7(int*); static void f8(int*);
    ShaderParameter(const ShaderParameter&);
    ~ShaderParameter();
    ShaderParameter& operator=(const ShaderParameter&);
    int pad0[16];
};

class ShaderParameterList {
public:
    std::vector<ShaderParameter> items;
    void Clear(bool releaseMemory);
};
}

namespace Umbra {
namespace LibraryDefs {
class Services {
public:
    Services();
    virtual ~Services();
};
}
class Library {
public:
    static void __cdecl init(int a, int b, void* c);
};
}

namespace Graphics {
void* __cdecl GetDirectDriver();
}

class RenderContext;
extern RenderContext g_viewState;
extern bool g_umbraInitialized;
extern void* g_pUmbraRenderer;
extern void* g_umbraServices;

namespace Renderer {
class SubmissionQueueNULL {
    public:
        int pad[0x30 / 4];
        SubmissionQueueNULL();
    };
class EclipseUmbraServices : public Umbra::LibraryDefs::Services {
    public:
        void* renderer;
        EclipseUmbraServices(void* r) { renderer = r; }
        virtual ~EclipseUmbraServices();
        virtual void error();
        virtual void allocateMemory();
    };
class EclipseToolsetUmbraServices : public EclipseUmbraServices {
    public:
        EclipseToolsetUmbraServices(void* r) : EclipseUmbraServices(r) {}
        virtual void allocateMemory();
    };
extern SubmissionQueueNULL* g_umbraSubmissionQueue;
extern bool g_umbraSkippedForMultiGpu;
void __cdecl ResolveUmbraDepthPassIds(bool flag);
void InitUmbra(bool toolset);
}

// From src/Rendering/0x00459060_SetTextureQuality.cpp
// FUNCTION: 0x00459060
void __cdecl SetTextureQuality(int level)
{
    g_graphics->WaitForRenderThread();
    g_textureQuality = level;
    if (g_textureManagerCreated != 0) {
        EclipseGame::Get()->SetTextureQuality(level);
        int skip = 2 + ((level != 0) ? -1 : 0);
        TexManager::TextureManager::Get()->SetMipSkip(skip);
        TexManager::TextureManager::Get()->ReloadTextures(false);
    }
}

// From src/Rendering/0x004591C0_Renderer_SetLowEndHardwareMode.cpp
// FUNCTION: 0x004591C0
void Renderer::SetLowEndHardwareMode(bool low_end)
{
    CClientOptions* opts = g_ClientOptions;
    g_lowEndHardwareMode = low_end;
    if (low_end) {
        SetGraphicsDetailLevel(0);
        if (opts != 0) {
            opts->sub4F0.slot21(0);
            opts->sub500.slot21(1);
            return;
        }
    }
    else if (opts != 0) {
        opts->sub500.slot21(0);
    }
}

// From src/Rendering/0x00459860_Renderer_Renderer_CollectResourceFootprint.cpp
// FUNCTION: 0x00459860
void Renderer::Renderer::CollectResourceFootprint(int arg)
{
    if (r14.unk0 != 0) {
        r14.GetDword_0x0()->Unk2(arg);
    }
    if (r20.unk0 != 0) {
        r20.GetDword_0x0()->Unk2(arg);
    }
}

// From src/Rendering/0x0045A410_Renderer_ShaderParameterList_Clear.cpp
// FUNCTION: 0x0045A410
void Renderer::ShaderParameterList::Clear(bool releaseMemory)
{
    if (releaseMemory) {
        items.erase(items.begin(), items.end());
        std::vector<ShaderParameter>().swap(items);
    } else {
        if (!items.empty()) {
            items.resize(0);
        }
    }
}

// From src/Rendering/0x0045B4D0_Renderer_InitUmbra.cpp
// FUNCTION: 0x0045B4D0
void Renderer::InitUmbra(bool toolset)
{
    if (!g_umbraInitialized) {
        void* drv = Graphics::GetDirectDriver();
        g_pUmbraRenderer = ((void* (__thiscall*)(void*))(*(void***)drv)[0x164 / 4])(drv);
        if (toolset) {
            g_umbraServices = new EclipseToolsetUmbraServices(g_pUmbraRenderer);
        } else {
            g_umbraServices = new EclipseUmbraServices(g_pUmbraRenderer);
        }
        Umbra::Library::init(0, 1, g_umbraServices);
        g_umbraInitialized = true;
        g_umbraSubmissionQueue = new SubmissionQueueNULL();
        ResolveUmbraDepthPassIds(false);
        int* st = (int*)((void* (__thiscall*)(void*))(*(void***)drv)[0xa8 / 4])(drv);
        bool skip = st[4] > 1;
        g_umbraSkippedForMultiGpu = skip;
    }
    void* con = Console::Console::Get();
    void** cvt = *(void***)con;
    ((void(__thiscall*)(void*, void*))cvt[0x3c / 4])(con, &g_viewState);
}
