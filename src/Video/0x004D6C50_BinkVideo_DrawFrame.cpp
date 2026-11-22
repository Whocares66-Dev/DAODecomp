// Candidate for 0x004D6C50 BinkVideo::DrawFrame.

#include <windows.h>
#include <string.h>

typedef void (__thiscall *VFn1)(void* self, int a);
typedef void (__thiscall *VFn2)(void* self, int a, int b);
typedef void (__thiscall *VFn3)(void* self, int a, int b, int c);
typedef void* (__thiscall *VFn4)(void* self, int a, int b, int c, int d);
typedef void (__thiscall *VFn5)(void* self, int a, int b, int c, int d, int e);

#define VSLOT(obj, off) ((*(void***)(obj))[(off) / 4])
#define CPY(dst, src) (*(unsigned*)&(dst) = *(unsigned*)&(src))

struct Stub {
    Stub* GetDword_0x0();
    int GetDword_0x34();
};

extern int g_binkAlphaPixelShader[2];
extern int g_binkNoAlphaPixelShader[2];
extern int g_binkQuadVertexBuffer;
extern int g_binkVertexDeclaration;

struct BinkVertex { float x,y,z,w,u,v; };

namespace Graphics { class GraphicsDriver; }

class BinkVideo {
public:
    static int s_alphaPsAlpha;
    static int s_alphaPsYplane;
    static int s_alphaPsCrplane;
    static int s_alphaPsCbplane;
    static int s_alphaPsAplane;
    static int s_noAlphaPsAlpha;
    static int s_noAlphaPsYplane;
    static int s_noAlphaPsCrplane;
    static int s_noAlphaPsCbplane;
    static void DrawFrame(Graphics::GraphicsDriver* dev, void* frame, int b, int c, float f1, float f2, float f3, float f4, float f5);
};

// FUNCTION: 0x004D6C50
void BinkVideo::DrawFrame(Graphics::GraphicsDriver* dev, void* frame, int b, int c, float f1, float f2, float f3, float f4, float f5)
{
    int* planes = (int*)((char*)frame + (((int*)frame)[0xd] << 4));

    ((VFn2)VSLOT(dev, 0x9c))(dev, 0, 0);
    ((VFn2)VSLOT(dev, 0x9c))(dev, 3, 0);
    ((VFn2)VSLOT(dev, 0x9c))(dev, 7, 0x17);

    if (planes[3] != 0) {
        ((VFn1)VSLOT(dev, 0x94))(dev, ((Stub*)&g_binkAlphaPixelShader)->GetDword_0x0()->GetDword_0x34());
        ((VFn3)VSLOT(dev, 0x138))(dev, ((Stub*)&g_binkAlphaPixelShader)->GetDword_0x0()->GetDword_0x34(), BinkVideo::s_alphaPsAlpha, (int)&f5);
        ((VFn2)VSLOT(dev, 0x120))(dev, planes[0], BinkVideo::s_alphaPsYplane);
        ((VFn2)VSLOT(dev, 0x120))(dev, planes[1], BinkVideo::s_alphaPsCrplane);
        ((VFn2)VSLOT(dev, 0x120))(dev, planes[2], BinkVideo::s_alphaPsCbplane);
        ((VFn2)VSLOT(dev, 0x120))(dev, planes[3], BinkVideo::s_alphaPsAplane);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsYplane, 3, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsYplane, 4, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsYplane, 0, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsYplane, 1, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsYplane, 2, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCrplane, 3, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCrplane, 4, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCrplane, 0, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCrplane, 1, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCrplane, 2, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCbplane, 3, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCbplane, 4, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCbplane, 0, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCbplane, 1, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsCbplane, 2, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsAplane, 3, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsAplane, 4, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsAplane, 0, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsAplane, 1, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_alphaPsAplane, 2, 2);
        ((VFn2)VSLOT(dev, 0x9c))(dev, 0xb, 1);
        ((VFn2)VSLOT(dev, 0x9c))(dev, 5, 0xc);
        ((VFn2)VSLOT(dev, 0x9c))(dev, 6, 0xd);
    } else {
        ((VFn1)VSLOT(dev, 0x94))(dev, ((Stub*)&g_binkNoAlphaPixelShader)->GetDword_0x0()->GetDword_0x34());
        ((VFn3)VSLOT(dev, 0x138))(dev, ((Stub*)&g_binkNoAlphaPixelShader)->GetDword_0x0()->GetDword_0x34(), BinkVideo::s_noAlphaPsAlpha, (int)&f5);
        ((VFn2)VSLOT(dev, 0x120))(dev, planes[0], BinkVideo::s_noAlphaPsYplane);
        ((VFn2)VSLOT(dev, 0x120))(dev, planes[1], BinkVideo::s_noAlphaPsCrplane);
        ((VFn2)VSLOT(dev, 0x120))(dev, planes[2], BinkVideo::s_noAlphaPsCbplane);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsYplane, 3, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsYplane, 4, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsYplane, 0, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsYplane, 1, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsYplane, 2, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCrplane, 3, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCrplane, 4, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCrplane, 0, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCrplane, 1, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCrplane, 2, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCbplane, 3, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCbplane, 4, 7);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCbplane, 0, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCbplane, 1, 2);
        ((VFn3)VSLOT(dev, 0xa0))(dev, BinkVideo::s_noAlphaPsCbplane, 2, 2);
        if (0.9990000128746033 <= f5) {
            ((VFn2)VSLOT(dev, 0x9c))(dev, 0xb, 0);
        } else {
            ((VFn2)VSLOT(dev, 0x9c))(dev, 0xb, 1);
            ((VFn2)VSLOT(dev, 0x9c))(dev, 5, 0xc);
            ((VFn2)VSLOT(dev, 0x9c))(dev, 6, 0xd);
        }
    }

    BinkVertex* p = (BinkVertex*)((VFn4)VSLOT(dev, 0x158))(dev, (int)g_binkQuadVertexBuffer, 0, 0, 1);
    p[0].x = f1;
    p[0].y = f2;
    p[0].z = 0.0f;
    p[0].w = 1.0f;
    p[0].u = 0.0f;
    p[0].v = 0.0f;
    p[1] = p[0];
    p[1].x = (float)b * f3 + f1;
    p[1].u = 1.0f;
    p[2] = p[0];
    p[2].y = (float)c * f4 + f2;
    p[2].v = 1.0f;
    CPY(p[3].x, p[1].x);
    CPY(p[3].y, p[1].y);
    memcpy(&p[3].z, &p[1].z, 12);
    CPY(p[3].v, p[1].v);
    p[3].y = p[2].y;
    p[3].v = 1.0f;
    ((VFn1)VSLOT(dev, 0x15c))(dev, (int)g_binkQuadVertexBuffer);
    ((VFn5)VSLOT(dev, 0x70))(dev, (int)g_binkVertexDeclaration, 1, -1, 0, 0);
}

