namespace Renderer {
class FrameBufferEffects {
public:
    static void SetAreaColorCurve(void* curve);
    static void ClearAreaColorCurve();
};
}

class CCArea {
public:
    int pad0[0x5F4 / 4];
    Renderer::FrameBufferEffects* frameEffects;
    int pad1[(0x6B8 - 0x5F8) / 4];
    int colorCurveBuf[5];
    int colorCurveSize;
    void SetCurrentFrameEffects(bool active);
};

Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

// FUNCTION: 0x0067B1B0
void CCArea::SetCurrentFrameEffects(bool active)
{
    if (active) {
        g_currentFrameBufferEffects = frameEffects;
        if (colorCurveSize == 0) {
            Renderer::FrameBufferEffects::ClearAreaColorCurve();
            return;
        }
        Renderer::FrameBufferEffects::SetAreaColorCurve(&colorCurveBuf);
        return;
    }
    g_currentFrameBufferEffects = 0;
}
