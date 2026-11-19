#include <windows.h>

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

namespace Console {
class Console {
public:
    static void* __cdecl Get();
};
}

class RenderContext;
extern RenderContext g_viewState;
extern bool g_umbraInitialized;
extern void* g_pUmbraRenderer;
extern void* g_umbraServices;

class Renderer {
public:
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

    static SubmissionQueueNULL* g_umbraSubmissionQueue;
    static bool g_umbraSkippedForMultiGpu;

    static void __cdecl ResolveUmbraDepthPassIds(bool flag);
    static void InitUmbra(bool toolset);
};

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
