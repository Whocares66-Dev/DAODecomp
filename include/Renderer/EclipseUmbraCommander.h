#pragma once
#include <stddef.h>
#include "Umbra/Commander.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/IUmbraRenderer.h"
#include "Graphics/IRenderableNode.h"
namespace Renderer { class FrameBufferResource; }

namespace Renderer
{
class EclipseUmbraScene;
extern bool g_umbraSkippedForMultiGpu;

class EclipseUmbraCommander : public Umbra::Commander
{
  public:
    EclipseUmbraCommander(EclipseUmbraScene *owner); // 0x0045C6C0
    // The destructor is the implicit one (0x0045C780)
    virtual void command(unsigned int); // 0x0045C8E0
    void DrawVisible();                 // 0x0045BDB0
    void DrawVisibleOnDirectDriver();   // 0x0045BEE0
    void FlushQueries();                // 0x0045C7C0

    EclipseUmbraScene *owner;                           // +0x08
    unsigned char flag;                                 // +0x0C
    ECBase::ECDynArray<Graphics::IRenderableNode *> v1; // +0x10
    ECBase::ECDynArray<Graphics::IRenderableNode *> v2; // +0x20
    ECBase::ECDynArray<Graphics::IRenderableNode *> v3; // +0x30
};
typedef char EclipseUmbraCommander_off_owner[offsetof(EclipseUmbraCommander, owner) == 0x08 ? 1 : -1];
typedef char EclipseUmbraCommander_off_flag[offsetof(EclipseUmbraCommander, flag) == 0x0C ? 1 : -1];
typedef char EclipseUmbraCommander_off_v1[offsetof(EclipseUmbraCommander, v1) == 0x10 ? 1 : -1];
typedef char EclipseUmbraCommander_off_v2[offsetof(EclipseUmbraCommander, v2) == 0x20 ? 1 : -1];
typedef char EclipseUmbraCommander_off_v3[offsetof(EclipseUmbraCommander, v3) == 0x30 ? 1 : -1];
typedef char EclipseUmbraCommander_size[sizeof(EclipseUmbraCommander) == 0x40 ? 1 : -1];

FrameBufferResource *__cdecl GetPreallocatedResource(int);
unsigned __cdecl GetMinOfLimits();
} // namespace Renderer
extern Renderer::IUmbraRenderer *g_pUmbraRenderer;
extern unsigned char g_depthPassColorWrite, g_rendererSceneEnabled;
extern bool g_inUmbraDepthPass, g_umbraDrawDisabled;

// Free functions defined in EclipseUmbraCommander.cpp, declared here once for all users.
namespace Renderer
{
class RenderContext;
} // namespace Renderer

namespace Renderer
{
RenderContext * GetViewState();
} // namespace Renderer
