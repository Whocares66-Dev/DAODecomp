// Candidate for 0x0045AFE0 Renderer::GetMinOfLimits.

extern unsigned int g_multisampleRequest;
extern unsigned int g_multisampleLimit;

namespace Renderer {

// FUNCTION: 0x0045AFE0
unsigned int GetMinOfLimits(void)
{
    unsigned int a = g_multisampleLimit;
    unsigned int b = g_multisampleRequest;
    if (a < b)
        return a;
    return b;
}

}
