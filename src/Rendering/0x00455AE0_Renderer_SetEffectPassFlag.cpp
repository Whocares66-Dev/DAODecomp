// Candidate for 0x00455AE0 Renderer::SetEffectPassFlag.

namespace Renderer {
extern bool g_effectPassFlag;
void SetEffectPassFlag();
}

// FUNCTION: 0x00455AE0
void Renderer::SetEffectPassFlag()
{
    if (g_effectPassFlag == false) {
        g_effectPassFlag = true;
    }
}
