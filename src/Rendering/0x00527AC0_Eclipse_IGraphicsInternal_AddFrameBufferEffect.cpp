#include "Eclipse/IGraphics.h"  // verified class header (tools/adopt.py)
namespace Renderer {
class Renderer {
public:
    void AddFrameBufferEffect(void* effect);
};
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527AC0
void Eclipse::IGraphicsInternal::AddFrameBufferEffect(void* effect)
{
    // Slot 0x60 returns the renderer here; the shared interface leaves its return unspecified.
    typedef Renderer::Renderer* (__thiscall *GetRenderer)(IGraphics*);
    reinterpret_cast<GetRenderer>((*reinterpret_cast<void***>(this))[0x60 / sizeof(void*)])(this)->AddFrameBufferEffect(effect);
}
