#pragma once
#include <stddef.h>
#include "Umbra/Commander.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/IUmbraRenderer.h"
#include "Graphics/IRenderableNode.h"

namespace Renderer
{
class FBRenderTargetResource;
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

    EclipseUmbraScene *owner;                                     // +0x08
    unsigned char batchOpen;                                      // +0x0C: set after BeginBatch, cleared after EndBatch
    ECBase::ECDynArray<Graphics::IRenderableNode *> queryNodes;   // +0x10: command 0x90, drawn by FlushQueries
    ECBase::ECDynArray<Graphics::IRenderableNode *> visibleNodes; // +0x20: command 0x30, drawn by DrawVisible
    ECBase::ECDynArray<Graphics::IRenderableNode *>
        queryObjectNodes; // +0x30: command 0x90 object nodes, drawn by FlushQueries
};

FBRenderTargetResource *__cdecl GetPreallocatedResource(int);
unsigned __cdecl GetMinOfLimits();
} // namespace Renderer
extern Renderer::IUmbraRenderer *g_pUmbraRenderer;
extern bool g_depthPassColorWrite;
extern unsigned char g_rendererSceneEnabled;
extern bool g_inUmbraDepthPass, g_umbraDrawDisabled;

// Free functions defined in EclipseUmbraCommander.cpp, declared here once for all users.
namespace Renderer
{
class RenderContext;
} // namespace Renderer

namespace Renderer
{
void __cdecl SetDepthPassColorWrite(bool enable);
RenderContext *GetViewState();
} // namespace Renderer
