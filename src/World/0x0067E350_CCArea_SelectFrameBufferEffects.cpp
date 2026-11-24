#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
class CCArea {
public:
    char pad0[0x5F4];
    Renderer::FrameBufferEffects* frameEffects;
    void SelectFrameBufferEffects(void* source);
};

// FUNCTION: 0x0067E350
void CCArea::SelectFrameBufferEffects(void* source)
{
    Renderer::FrameBufferEffects* effects = this->frameEffects;
    if (source != 0) {
        Renderer::FrameBufferEffects* p = *(Renderer::FrameBufferEffects**)((char*)source + 0x260);
        if (p->effects.RawFirst() != 0) {
            long count = (char*)p->effects.RawLast() - (char*)p->effects.RawFirst();
            if ((unsigned)(count >> 2) > 0) {
                effects = p;
            }
        }
    }
    if (effects != 0 && effects != g_currentFrameBufferEffects) {
        effects->BlendValuesFrom(g_currentFrameBufferEffects, 2.0f);
    }
    g_currentFrameBufferEffects = effects;
}

