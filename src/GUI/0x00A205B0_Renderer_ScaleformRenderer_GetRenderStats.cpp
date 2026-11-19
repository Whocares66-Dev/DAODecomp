namespace Renderer {
class ScaleformRenderer {
public:
    int pad0[0x22C / 4];
    int unk22C;
    int unk230;
    int unk234;
    int unk238;

    void GetRenderStats(void* stats, bool reset);
};
}

// FUNCTION: 0x00A205B0
void Renderer::ScaleformRenderer::GetRenderStats(void* stats, bool reset)
{
    if (stats != 0) {
        int* out = (int*)stats;
        out[0] = unk22C;
        out[1] = unk230;
        out[2] = unk234;
        out[3] = unk238;
    }
    if (reset) {
        unk22C = 0;
        unk230 = 0;
        unk234 = 0;
        unk238 = 0;
    }
}
