// Candidate for 0x00461B30 Renderer::FBRenderTargetResource::AdoptShared.

#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
class Stub {
public:
    void* GetDword_0x0();
};

class ResourceHandle {
public:
    void operator=(void* h);
};

namespace Graphics {

}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class D3DSurface;

class D3DSub {
public:
    virtual void vf00();
    virtual void vf04(int a, int b, unsigned c, unsigned d, float e, float f);
};

class D3DSurface {
public:
    virtual void vf00();
    virtual unsigned vf04();
    virtual unsigned vf08();
    float unk4;
    float f8;
    float fC;
    D3DSub* sub10;
};

class D3DDevice {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual D3DSurface* vfD4(void* a, int b, int c);
};

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual D3DDevice* vf1C();
};
}

namespace Renderer {
class FBRenderTargetResource {
public:
    void AdoptShared(void* sharedHandle);
    virtual void SetAttribute();
    virtual void Create();
    virtual void slot2();
    virtual ~FBRenderTargetResource();
    virtual void slot4();
    virtual void SetFormat(int format);
    virtual void SetDepthFormat(int format);
    int pad4[(0x28 - 4) / 4];
    unsigned char dirty;
    unsigned char pad29[3];
    int unk2C;
    int unk30;
    float unk34;
    float unk38;
    int unk3C;
    int pad40[(0x4C - 0x40) / 4];
    unsigned unk4C;
    int unk50;
    D3DSurface* unk54;
    int pad58[(0x74 - 0x58) / 4];
    unsigned char unk74;
};
}

// FUNCTION: 0x00461B30
void Renderer::FBRenderTargetResource::AdoptShared(void* sharedHandle)
{
    if (*(int*)sharedHandle != 0) {
        Graphics::Texture* tex = (Graphics::Texture*)((Stub*)sharedHandle)->GetDword_0x0();
        if (tex->GetType() == 1) {
            D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            D3DDevice* dev = mgr->vf1C();
            void* attr = ((SmartData::Attribute*)((Stub*)sharedHandle)->GetDword_0x0())->Get();
            unk54 = dev->vfD4(attr, 0, unk50);
            ((ResourceHandle*)&pad58)->operator=(sharedHandle);
            unsigned uVar4 = unk54->vf04();
            unsigned uVar5 = unk54->vf08();
            unk4C |= 8;
            unk30 = uVar5;
            unk2C = uVar4;
            unk54->sub10->vf04(0, 0, uVar4, uVar5, 0.0f, 1.0f);
            unk54->f8 = unk34;
            unk54->fC = unk38;
            unk74 = 1;
            dirty = 1;
        }
    }
}
