struct Mat {
    int a;
    float b, c, d, e, f, g;
    int h, i;
    Mat& operator=(const Mat& o) {
        a = o.a; b = o.b; c = o.c; d = o.d; e = o.e; f = o.f; g = o.g; h = o.h; i = o.i;
        return *this;
    }
};

namespace Renderer {
class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int unk0;
        int unk4;
        int unk8;
        int pad0C[9];
        Mat m;
        void SetCxform(void* cxform);
        void SetBitmap(const void* fill, void* cxform);
    };
};
}

// FUNCTION: 0x00A20C20
void Renderer::ScaleformRenderer::FillStyle::SetBitmap(const void* fill, void* cxform)
{
    unk0 = 2;
    m = *(const Mat*)fill;
    unk8 = -1;
    SetCxform(cxform);
}
