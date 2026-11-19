// Candidate for 0x00A20380 Renderer::ScaleformRenderer::SetUserMatrix.

namespace Renderer {

class ScaleformRenderer {
public:
    int pad0[0x1C4 / 4];
    float userMatrix[6];

    void SetUserMatrix(const float* matrix6);
};

}

// FUNCTION: 0x00A20380
void Renderer::ScaleformRenderer::SetUserMatrix(const float* matrix6)
{
    for (int i = 0; i < 6; ++i)
        userMatrix[i] = matrix6[i];
}
