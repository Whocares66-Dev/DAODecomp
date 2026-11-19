// Candidate for 0x00A20340 Renderer::ScaleformRenderer::SetMatrix.

namespace Renderer {

class ScaleformRenderer {
public:
    int pad0[0x1F4 / 4];
    float matrix[6];

    void SetMatrix(const float* matrix6);
};

}

// FUNCTION: 0x00A20340
void Renderer::ScaleformRenderer::SetMatrix(const float* matrix6)
{
    matrix[0] = matrix6[0];
    matrix[1] = matrix6[1];
    matrix[2] = matrix6[2];
    matrix[3] = matrix6[3];
    matrix[4] = matrix6[4];
    matrix[5] = matrix6[5];
}
