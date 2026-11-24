#include "Renderer/FrameBufferResource.h"  // verified class header (tools/adopt.py)
#include "WStringMap.h"

namespace Renderer {
class FrameBufferEffect {
public:
    void BroadcastEvent(int event);
    int pad0[0x34/4];
    WStringMap<void*> resources;
};
}

// FUNCTION: 0x0045F770
void Renderer::FrameBufferEffect::BroadcastEvent(int event) {
    WStringMap<void*>::Iterator i;
    for (resources.Begin(i); i.valid; resources.Next(i)) {
        static_cast<FrameBufferResource*>(resources.Value(i))->OnEvent(event);
    }
}
