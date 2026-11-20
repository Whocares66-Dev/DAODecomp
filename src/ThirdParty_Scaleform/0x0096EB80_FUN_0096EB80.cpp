namespace Renderer {
class ScaleformRenderer {
public:
    int pad0[0x48 / 4];
    float values[6];
    void FUN_0096EB80(const float* source);
};
}

// FUNCTION: 0x0096EB80
void Renderer::ScaleformRenderer::FUN_0096EB80(const float* source)
{
    values[0] = source[0];
    values[1] = source[1];
    values[2] = source[2];
    values[3] = source[3];
    values[4] = source[4];
    values[5] = source[5];
}
