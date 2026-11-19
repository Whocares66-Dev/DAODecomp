// Candidate for 0x00455B00 Renderer::ClearEffectPassFlag.

namespace Renderer {
extern bool g_effectPassFlag;
void ClearEffectPassFlag();
}

// FUNCTION: 0x00455B00
void Renderer::ClearEffectPassFlag(void)
{
    if (g_effectPassFlag) {
        g_effectPassFlag = false;
    }
}
