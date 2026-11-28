#include <windows.h>
#include "Console/Console.h"

namespace Umbra
{
namespace LibraryDefs
{
class Services
{
  public:
    Services();
    virtual ~Services();
};
} // namespace LibraryDefs
class Library
{
  public:
    static void __cdecl init(int a, int b, void *c);
};
} // namespace Umbra

namespace Graphics
{
void *__cdecl GetDirectDriver();
}

class RenderContext;
extern RenderContext g_viewState;
extern bool g_umbraInitialized;
extern void *g_pUmbraRenderer;
extern void *g_umbraServices;

namespace Renderer
{
class SubmissionQueueNULL
{
  public:
    int pad[0x30 / 4];
    SubmissionQueueNULL();
};
class EclipseUmbraServices : public Umbra::LibraryDefs::Services
{
  public:
    void *renderer;
    EclipseUmbraServices(void *r)
    {
        renderer = r;
    }
    virtual ~EclipseUmbraServices();
    virtual void error();
    virtual void allocateMemory();
};
class EclipseToolsetUmbraServices : public EclipseUmbraServices
{
  public:
    EclipseToolsetUmbraServices(void *r) : EclipseUmbraServices(r)
    {
    }
    virtual void allocateMemory();
};
extern SubmissionQueueNULL *g_umbraSubmissionQueue;
extern bool g_umbraSkippedForMultiGpu;
void __cdecl ResolveUmbraDepthPassIds(bool flag);
void InitUmbra(bool toolset);
} // namespace Renderer

// FUNCTION: 0x0045B4D0
void Renderer::InitUmbra(bool toolset)
{
    if (!g_umbraInitialized)
    {
        void *drv = Graphics::GetDirectDriver();
        g_pUmbraRenderer = ((void *(__thiscall *)(void *))(*(void ***)drv)[0x164 / 4])(drv);
        if (toolset)
        {
            g_umbraServices = new EclipseToolsetUmbraServices(g_pUmbraRenderer);
        }
        else
        {
            g_umbraServices = new EclipseUmbraServices(g_pUmbraRenderer);
        }
        Umbra::Library::init(0, 1, g_umbraServices);
        g_umbraInitialized = true;
        g_umbraSubmissionQueue = new SubmissionQueueNULL();
        ResolveUmbraDepthPassIds(false);
        int *st = (int *)((void *(__thiscall *)(void *))(*(void ***)drv)[0xa8 / 4])(drv);
        bool skip = st[4] > 1;
        g_umbraSkippedForMultiGpu = skip;
    }
    void *con = Console::Console::Get();
    void **cvt = *(void ***)con;
    ((void(__thiscall *)(void *, void *))cvt[0x3c / 4])(con, &g_viewState);
}
