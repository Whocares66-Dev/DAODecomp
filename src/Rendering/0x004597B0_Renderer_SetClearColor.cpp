// Candidate for 0x004597B0 Renderer::SetClearColor.

namespace Renderer {

class Renderer {
public:
    int pad0[0x50 / 4];
    unsigned clearColor[4];

    void SetClearColor(float* rgba);
};

}

// FUNCTION: 0x004597B0
void Renderer::Renderer::SetClearColor(float* rgba)
{
    unsigned* src = (unsigned*)rgba;
    clearColor[0] = src[0];
    clearColor[1] = src[1];
    clearColor[2] = src[2];
    clearColor[3] = src[3];
}
