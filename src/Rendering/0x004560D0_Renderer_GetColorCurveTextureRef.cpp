// Candidate for 0x004560D0 Renderer::GetColorCurveTextureRef.

namespace Renderer {

extern int g_areaColorCurveTexture;
extern int g_defaultColorCurveTexture;

void* GetColorCurveTextureRef(void);

}

// FUNCTION: 0x004560D0
void* Renderer::GetColorCurveTextureRef(void)
{
    void* p = &g_defaultColorCurveTexture;
    if (g_areaColorCurveTexture != 0) {
        p = &g_areaColorCurveTexture;
    }
    return p;
}
