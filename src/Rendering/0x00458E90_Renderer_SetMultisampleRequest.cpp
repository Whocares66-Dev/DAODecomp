// Candidate for 0x00458E90 Renderer::SetMultisampleRequest.

extern int g_multisampleRequest;

namespace Renderer {

// FUNCTION: 0x00458E90
void SetMultisampleRequest(int level)
{
    if (g_multisampleRequest != level) {
        g_multisampleRequest = level;
    }
}

}
