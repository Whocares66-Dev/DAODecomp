namespace Renderer {
struct Color4 {
    int r, g, b, a;
    Color4& operator=(const Color4& o) { r = o.r; g = o.g; b = o.b; a = o.a; return *this; }
};
class FBRenderTargetResource {
public:
    void SetAutoClear(float* color);
    int pad0[0x4C / 4];
    unsigned unk4C;
    int pad50[3 + 1];
    Color4 clear;
};
}

// FUNCTION: 0x0045ED60
void Renderer::FBRenderTargetResource::SetAutoClear(float* color)
{
    unk4C |= 0x80;
    clear = *(Color4*)color;
}
