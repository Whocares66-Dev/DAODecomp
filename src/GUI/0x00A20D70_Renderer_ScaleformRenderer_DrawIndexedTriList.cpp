// Candidate for 0x00A20D70 Renderer::ScaleformRenderer::DrawIndexedTriList

namespace Renderer {

class GDynamicVertexStream {
public:
    int unk0;
    int unk4;
    bool PrepareIndexedPrimitive(void* drawParams);
    void DrawIndexedPrimitive();
};

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int type;
        void Apply(void* renderer);
    };

    int pad0[0x1F4 / 4];
    float matrix[6];                 // 0x1F4
    int pad1[(0x22C - 0x20C) / 4];
    int unk22C;                      // 0x22C
    int pad2;
    int unk234;                      // 0x234
    int pad3[(0x23C - 0x238) / 4];
    GDynamicVertexStream stream;     // 0x23C
    int unk244;                      // 0x244
    int unk248;                      // 0x248
    int unk24C;                      // 0x24C
    int pad4[(0x25C - 0x250) / 4];
    int unk25C;                      // 0x25C
    int pad5[(0x268 - 0x260) / 4];
    int unk268;                      // 0x268
    int unk26C;                      // 0x26C
    int pad6[(0x30C - 0x270) / 4];
    FillStyle fill;                  // 0x30C
    int unk310;                      // 0x310

    void SetVertexShader(int index);
    void ApplyMatrix(const float* m);
    void DrawIndexedTriList(int baseVertexIndex, int minVertexIndex, int numVertices, int startIndex, int triangleCount);
};

}

// FUNCTION: 0x00A20D70
void Renderer::ScaleformRenderer::DrawIndexedTriList(int baseVertexIndex, int minVertexIndex, int numVertices, int startIndex, int triangleCount)
{
    if (unk244 != 0 && unk248 != 0) {
        int mode = unk24C;
        if (fill.type == 3) {
            if (mode == 3) {
                unk25C = 2;
                SetVertexShader(2);
            } else if (mode == 4) {
                unk25C = 3;
                if (unk310 != 3) {
                    SetVertexShader(3);
                } else {
                    SetVertexShader(4);
                }
            }
        } else {
            SetVertexShader(0);
            unk25C = 0;
        }
        fill.Apply(this);
        ApplyMatrix(matrix);
        int params[5];
        params[0] = baseVertexIndex;
        params[1] = minVertexIndex;
        params[2] = numVertices;
        params[3] = startIndex;
        params[4] = triangleCount;
        if (stream.PrepareIndexedPrimitive(params)) {
            stream.DrawIndexedPrimitive();
            unk22C += triangleCount;
            unk234 += 1;
            unk268 = 0;
            unk26C = 0;
        }
    }
}
