#pragma once
#include <string.h>
namespace GRenderer {
class Cxform {
public:
    float values[8];
    Cxform();
    operator float*() { return values; }
    float& operator[](int i) { return values[i]; }
};
}
struct GMatrix2D { int pad[8]; void SetIdentity(); };
struct Mat {
    int a; float b,c,d,e,f,g; int h,i;
    Mat& operator=(const Mat& o) { a=o.a; b=o.b; c=o.c; d=o.d; e=o.e; f=o.f; g=o.g; h=o.h; i=o.i; return *this; }
};
struct Color {
    unsigned int value;
    Color(unsigned int v) : value(v) {}
    Color(const Color& o) : value(o.value) {}
};
namespace Renderer {
class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int unk0, unk4;
        union { unsigned int color; int unk8; };
        GRenderer::Cxform cx;
        union { unsigned char flag; unsigned char unk2c; };
        Mat m;
        Mat unk54;
        FillStyle();
        void Disable();
        void SetCxform(void* cxform);
        void SetColor(unsigned int color);
        void Apply(void* renderer);
        void SetBitmap(const void* fill, void* cxform);
        void SetGouraud(int type, const Mat* tex0, const Mat* tex1, const Mat* tex2, void* cxform);
    };
    int pad0[14];
    void* unk38;
    int pad3C[0xAF];
    int unk2F8;
    void SetPixelShader(int index);
    void ApplyBlendMode(int mode);
    void ApplySampleMode(int stage, int mode);
    void ApplyFillTexture(void* fill, int x);
    void ApplyCxform(const float* cxform);
    void ApplyColor(Color color);
};
}

