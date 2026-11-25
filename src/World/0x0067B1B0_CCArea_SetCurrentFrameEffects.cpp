#include "CCArea.h"
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
namespace Renderer {

}


Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

// FUNCTION: 0x0067B1B0
void CCArea::SetCurrentFrameEffects(bool active)
{
    if (active) {
        g_currentFrameBufferEffects = frameEffects;
        if (colorCurveName.size() == 0) {
            Renderer::FrameBufferEffects::ClearAreaColorCurve();
            return;
        }
        Renderer::FrameBufferEffects::SetAreaColorCurve(&colorCurveName);
        return;
    }
    g_currentFrameBufferEffects = 0;
}
