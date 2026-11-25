#include "Multithreading/Mutex.h"
#include "FixedArray.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Graphics/RenderTarget.h"  // verified class header (tools/adopt.py)
#include "Graphics/GraphicsDriver.h"

namespace Graphics { void* __cdecl GetCurrentDriver(); }
extern Multithreading::Mutex g_renderTargetMutex;

namespace Renderer {
extern FixedArray<unsigned int> s_boundTargets;  // 0x00C1E8D0: the target bound in each of the 5 slots
void SetRenderTarget(void* view, unsigned int slot);

static __forceinline Graphics::RenderTarget** SlotRef(unsigned int slot)
{
    Graphics::RenderTarget** p = &FixedArray<Graphics::RenderTarget*>::s_default;
    if (slot < s_boundTargets.Size()) {
        p = (Graphics::RenderTarget**)&s_boundTargets.Data()[slot];
    }
    return p;
}
}

// FUNCTION: 0x00455DA0
void Renderer::SetRenderTarget(void* view, unsigned int slot)
{
    if (slot < 5) {
        Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
        lock.Lock(-1);
        if (*SlotRef(slot) != (Graphics::RenderTarget*)view &&
            (view == 0 || (((Graphics::RenderTarget*)view)->flags & 0x100) == 0)) {
            if (*SlotRef(slot) != 0) {
                (*SlotRef(slot))->MarkUnbound();
            }
            Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
            Graphics::RenderTarget** w;
            if (slot >= s_boundTargets.Size()) {
                w = &FixedArray<Graphics::RenderTarget*>::s_default;
            } else {
                w = (Graphics::RenderTarget**)&s_boundTargets.Data()[slot];
            }
            *w = (Graphics::RenderTarget*)view;
            lock.Unlock();
            if (view != 0) {
                drv->SetRenderTargetTexture((Graphics::RenderTarget*)view, slot, 1, 1);
            } else {
                drv->UnbindRenderTarget(slot);
            }
        }
    }
}
