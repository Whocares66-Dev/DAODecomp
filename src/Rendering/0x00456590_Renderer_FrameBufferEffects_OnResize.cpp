#include <vector>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace Renderer {

class FrameBufferEffect {
public:
    void Refresh();
};

class FrameBufferEffects {
public:
    static int s_mainWidth;
    static int s_mainHeight;
    static float s_viewportScaleX;
    static float s_viewportScaleY;
    static void __cdecl OnResize(int width, int height, int targetWidth, int targetHeight, unsigned char force);
};

}

namespace Graphics { class RenderTarget {
public:
    virtual void vf00();
    virtual int vf04();
    virtual int vf08();
};

} 
extern Graphics::RenderTarget* g_mainRenderTarget;
extern std::vector<Renderer::FrameBufferEffect*> DAT_00c1eab0;
extern std::vector<Renderer::FrameBufferEffect*> DAT_00c1eac4;
extern std::vector<Renderer::FrameBufferEffect*>* g_currentFrameBufferEffects;

__forceinline Renderer::FrameBufferEffect* ReadEffect(Renderer::FrameBufferEffect*& effect) {
 _ReadWriteBarrier(); return effect;
}

// FUNCTION: 0x00456590
void __cdecl Renderer::FrameBufferEffects::OnResize(int width, int height, int targetWidth, int targetHeight, unsigned char force)
{
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    Graphics::RenderTarget* rt = g_mainRenderTarget;
    bool same = (s_mainWidth == width) & (s_mainHeight == height);
    if (rt != 0) {
        scaleX = (float)(unsigned int)targetWidth / (float)rt->vf04();
        scaleY = (float)(unsigned int)targetHeight / (float)g_mainRenderTarget->vf08();
        same = same & (s_viewportScaleX == scaleX);
        same = same & (s_viewportScaleY == scaleY);
    }
    if (same != true || force != 0) {
        s_mainWidth = width;
        s_viewportScaleX = scaleX;
        s_mainHeight = height;
        s_viewportScaleY = scaleY;
        for (unsigned i = 0; i < DAT_00c1eab0.size(); ++i) {
            ReadEffect(DAT_00c1eab0[i])->Refresh();
        }
        for (unsigned i = 0; i < DAT_00c1eac4.size(); ++i) {
            ReadEffect(DAT_00c1eac4[i])->Refresh();
        }
        if (g_currentFrameBufferEffects != 0) {
            for (unsigned i = 0; i < g_currentFrameBufferEffects->size(); ++i) {
                ReadEffect((*g_currentFrameBufferEffects)[i])->Refresh();
            }
        }
    }
}
