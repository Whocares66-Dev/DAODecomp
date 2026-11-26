#include "Graphics/LockedRect.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include <string.h>

typedef int (__thiscall *VFnCreate)(void* self, int a, int b, int c, int d, int e, int f);

typedef void (__thiscall *VFnRelease)(void* self, int arg);

__forceinline void CallSlotC4(void* obj, int arg)
{
    ((VFnRelease)(*(void***)obj)[0xc4 / 4])(obj, arg);
}

namespace Graphics {

}

struct RectI {
    int left;
    int top;
    int right;
    int bottom;
};

typedef int (__thiscall *VFnGet)(void* self);
typedef void (__thiscall *VFnLock)(void* self, int level, RectI* rc, Graphics::LockedRect* lr, int flags);

typedef void (__thiscall *VFnUnlock)(void* self, int arg);

__forceinline void CallSlot58(void* obj)
{
    ((VFnUnlock)(*(void***)obj)[0x58 / 4])(obj, 0);
}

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

namespace BinkVideo {
extern int s_alphaPsAlpha;
extern int s_alphaPsYplane;
extern int s_alphaPsCrplane;
extern int s_alphaPsCbplane;
extern int s_alphaPsAplane;
extern int s_noAlphaPsAlpha;
extern int s_noAlphaPsYplane;
extern int s_noAlphaPsCrplane;
extern int s_noAlphaPsCbplane;
void DrawFrame(Graphics::GraphicsDriver* dev, void* frame, int b, int c, float f1, float f2, float f3, float f4, float f5);
}

// From src/Video/0x004D68D0_BinkVideo_DestroyPlaneTextures.cpp
// FUNCTION: 0x004D68D0
void __cdecl BinkVideo_DestroyPlaneTextures(void* bink, int* frameBuffers)
{
    int* entries[2];
    entries[0] = frameBuffers;
    entries[1] = frameBuffers + 4;
    for (unsigned i = 0; i < 2; ++i) {
        int* p = entries[i];
        if (p[0] != 0) {
            CallSlotC4(bink, p[0]);
        }
        if (p[1] != 0) {
            CallSlotC4(bink, p[1]);
        }
        if (p[2] != 0) {
            CallSlotC4(bink, p[2]);
        }
        if (p[3] != 0) {
            CallSlotC4(bink, p[3]);
        }
    }
}

// From src/Video/0x004D6960_BinkVideo_CreatePlaneTextures.cpp
// FUNCTION: 0x004D6960
int __cdecl BinkVideo_CreatePlaneTextures(void* device, void* frameBuffers)
{
    unsigned char* base = (unsigned char*)frameBuffers;
    frameBuffers = (void*)0;
    if (*(int*)(base + 0x20) > 0) {
        int* e = (int*)(base + 8);
        int* f = (int*)(base + 0x44);
        do {
            e[-2] = 0;
            e[0] = 0;
            e[-1] = 0;
            e[1] = 0;
            if (f[-3] != 0) {
                e[-2] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x24), *(int*)(base + 0x28), 1, 1, 0xc, 1);
            }
            if (f[0] != 0) {
                e[-1] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x2c), *(int*)(base + 0x30), 1, 1, 0xc, 1);
            }
            if (f[3] != 0) {
                e[0] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x2c), *(int*)(base + 0x30), 1, 1, 0xc, 1);
            }
            if (f[6] != 0) {
                e[1] = ((VFnCreate)(*(void***)device)[0xac / 4])(device, *(int*)(base + 0x24), *(int*)(base + 0x28), 1, 1, 0xc, 1);
            }
            frameBuffers = (void*)((int)frameBuffers + 1);
            e = e + 4;
            f = f + 12;
        } while ((int)frameBuffers < *(int*)(base + 0x20));
    }
    return true;
}

// From src/Video/0x004D6A50_BinkVideo_LockPlaneTextures.cpp
// FUNCTION: 0x004D6A50
void __cdecl BinkVideo_LockPlaneTextures(void* bink)
{
    unsigned char* base = (unsigned char*)bink;
    int cur = *(int*)(base + 0x34);
    Graphics::LockedRect lr;
    RectI rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 0;
    rc.bottom = 0;
    int i = 0;
    if (0 < *(int*)(base + 0x20)) {
        void** e = (void**)(base + 8);
        int* o = (int*)(base + 0x40);
        do {
            int flags = (i != cur) ? 2 : 0;
            rc.right = ((VFnGet)(*(void***)e[-2])[0x10 / 4])(e[-2]);
            rc.bottom = ((VFnGet)(*(void***)e[-2])[0x14 / 4])(e[-2]);
            ((VFnLock)(*(void***)e[-2])[0x54 / 4])(e[-2], 0, &rc, &lr, flags);
            o[-1] = (int)lr.bits;
            o[0] = lr.pitch;

            rc.right = ((VFnGet)(*(void***)e[-1])[0x10 / 4])(e[-1]);
            rc.bottom = ((VFnGet)(*(void***)e[-1])[0x14 / 4])(e[-1]);
            ((VFnLock)(*(void***)e[-1])[0x54 / 4])(e[-1], 0, &rc, &lr, flags);
            o[2] = (int)lr.bits;
            o[3] = lr.pitch;

            rc.right = ((VFnGet)(*(void***)e[0])[0x10 / 4])(e[0]);
            rc.bottom = ((VFnGet)(*(void***)e[0])[0x14 / 4])(e[0]);
            ((VFnLock)(*(void***)e[0])[0x54 / 4])(e[0], 0, &rc, &lr, flags);
            o[5] = (int)lr.bits;
            o[6] = lr.pitch;

            if (e[1] != 0) {
                rc.right = ((VFnGet)(*(void***)e[1])[0x10 / 4])(e[1]);
                rc.bottom = ((VFnGet)(*(void***)e[1])[0x14 / 4])(e[1]);
                ((VFnLock)(*(void***)e[1])[0x54 / 4])(e[1], 0, &rc, &lr, flags);
                o[8] = (int)lr.bits;
                o[9] = lr.pitch;
            }
            ++i;
            e += 4;
            o += 12;
        } while (i < *(int*)(base + 0x20));
    }
}

// From src/Video/0x004D6BD0_BinkVideo_UnlockPlaneTextures.cpp
// FUNCTION: 0x004D6BD0
void __cdecl BinkVideo_UnlockPlaneTextures(void* frameBuffers, void* bink)
{
    unsigned char* base = (unsigned char*)frameBuffers;
    int i = 0;
    if (*(int*)(base + 0x20) > 0) {
        void** p = (void**)(base + 8);
        int* d = (int*)(base + 0x48);
        do {
            CallSlot58(p[-2]);
            d[-3] = 0;
            CallSlot58(p[-1]);
            d[0] = 0;
            CallSlot58(p[0]);
            d[3] = 0;
            if (p[1] != 0) {
                ((VFnUnlock)(*(void***)p[1])[0x58 / 4])(p[1], 0);
                d[6] = 0;
            }
            i = i + 1;
            p = p + 4;
            d = d + 12;
        } while (i < *(int*)(base + 0x20));
    }
}

// From src/Video/0x004D6C50_BinkVideo_DrawFrame.cpp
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
