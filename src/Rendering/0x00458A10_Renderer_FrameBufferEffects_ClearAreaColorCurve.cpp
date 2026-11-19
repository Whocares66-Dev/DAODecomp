namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace Renderer {
extern General::SafePointer g_areaColorCurveTexture;

namespace FrameBufferEffects {

// FUNCTION: 0x00458A10
void ClearAreaColorCurve(void)
{
    g_areaColorCurveTexture.Assign(0);
}

}
}
