struct Mat {
    int a; float b,c,d,e,f,g; int h,i;
    Mat& operator=(const Mat& o) { a=o.a; b=o.b; c=o.c; d=o.d; e=o.e; f=o.f; g=o.g; h=o.h; i=o.i; return *this; }
};
namespace Renderer { class ScaleformRenderer { public: class FillStyle { public:
    int unk0, unk4, unk8; float cx[8]; unsigned char flag; Mat m; Mat unk54;
    void SetCxform(void* cxform);
    void SetBitmap(const void* fill, void* cxform);
    void SetGouraud(int type, const Mat* tex0, const Mat* tex1, const Mat* tex2, void* cxform);
}; }; }
__forceinline const Mat* Select(const Mat* a, const Mat* b) { return a ? a : b; }
#include <string.h>
void Renderer::ScaleformRenderer::FillStyle::SetCxform(void* cxform) {
    memcpy(cx,cxform,32);
    if (!(cx[1] > 1.0f) && !(cx[3] > 1.0f) && !(cx[5] > 1.0f) && !(cx[7] > 1.0f)) { flag=0; return; } flag=1;
}
void Renderer::ScaleformRenderer::FillStyle::SetBitmap(const void* fill, void* cxform) {
    unk0=2; m=*(const Mat*)fill; unk8=-1; SetCxform(cxform);
}
// FUNCTION: 0x00A20C80
void Renderer::ScaleformRenderer::FillStyle::SetGouraud(int type, const Mat* tex0, const Mat* tex1, const Mat* tex2, void* cxform) {
    if (!tex0 && !tex1 && !tex2) { SetCxform(cxform); m.a=0; } else { const Mat* t=tex0; if (!t) t=tex1; SetBitmap(t,cxform); if (tex1) unk54=*tex1; }
    unk4=type; unk0=3;
}





