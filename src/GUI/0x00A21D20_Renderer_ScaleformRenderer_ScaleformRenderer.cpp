#include <windows.h>

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl();
    int refs[3];
};

class GLock {
public:
    GLock(unsigned int spinCount = 0);
    ~GLock();
    int pad[5];
};

class GMatrix2D {
public:
    GMatrix2D() { SetIdentity(); }
    void SetIdentity();
    int m[6];
};

class GRenderer {
public:
class Cxform {
public:
    Cxform();
    float c[8];
};
};

namespace Graphics {
class GraphicsDriver {
public:
    virtual void* slot0();  virtual void* slot1();  virtual void* slot2();  virtual void* slot3();
    virtual void* slot4();  virtual void* slot5();  virtual void* slot6();  virtual void* slot7();
    virtual void* slot8();  virtual void* slot9();  virtual void* slot10(); virtual void* slot11();
    virtual void* slot12(); virtual void* slot13(); virtual void* slot14(); virtual void* slot15();
};
}
namespace D3DDriver {
class D3DGraphicsDriverManager : public Graphics::GraphicsDriver {
public:
    static D3DGraphicsDriverManager* Get();
};
}

class GArrayDataBase {
public:
    GArrayDataBase() : unk0(0), unk4(0), unk8(0) {}
    ~GArrayDataBase() { Clear(); }
    void Clear();
    int unk0, unk4; volatile int unk8;
    int unkC;
};

namespace Renderer {

class GDynamicVertexStream {
public:
    GDynamicVertexStream();
    ~GDynamicVertexStream();
    bool Initialize();
    __forceinline void Reset() { unk20 = 0; Initialize(); }
    int pad0[8];
    int unk20;
    int pad1[(0xb4 - 0x24) / 4];
};

class ScaleformRenderer : public GRefCountBaseImpl {
public:
    class ShaderRecord {
    public:
        ShaderRecord() throw();
        ~ShaderRecord() throw();
        int pad[7];
    };

    class FillStyle {
    public:
        FillStyle();
        int pad[0x78 / 4];
    };

    ScaleformRenderer();
    virtual ~ScaleformRenderer();
    bool LoadShaders();

    GLock lock;                       // 0x10
    unsigned char unk24;              // 0x24
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    Graphics::GraphicsDriver* unk38;
    int unk3C;
    ShaderRecord shaders1[7];         // 0x40
    int currentPixelShader;           // 0x104
    struct { ShaderRecord shader; int unk1C; } shaders2[5];        // 0x108
    int currentShader;                // 0x1a8
    int unk1AC;
    unsigned char unk1B0, unk1B1, unk1B2, unk1B3;
    int unk1B4;
    int unk1B8;
    int pad1BC[(0x1c4 - 0x1bc) / 4];
    GMatrix2D userMatrix;             // 0x1c4
    GMatrix2D matrix;                 // 0x1dc
    GMatrix2D matrix2;                // 0x1f4
    GRenderer::Cxform cxform;         // 0x20c
    int unk22C, unk230, unk234, unk238;
    GDynamicVertexStream vs;          // 0x23c
    int unk2F0; volatile int unk2F4;
    int unk2F8;
    GArrayDataBase arr;
    FillStyle fill[2];                // 0x30c
    bool unk3FC;
    int sentinel0;                    // 0x400
    int sentinel1;                    // 0x404
};

}

// FUNCTION: 0x00A21D20
Renderer::ScaleformRenderer::ScaleformRenderer() : unk22C(0), unk230(0), unk234(0), unk238(0)
{
    int* sentinel = &sentinel0;
    sentinel[0] = (int)sentinel;
    sentinel[1] = (int)sentinel;
    unk24 = 0;
    unk30 = 0x400;
    unk34 = 0x300;
    unk28 = 0;
    unk2C = 0;
    Graphics::GraphicsDriver* d = (Graphics::GraphicsDriver*)D3DDriver::D3DGraphicsDriverManager::Get()->slot7();
    unk38 = d;
    unk1AC = (int)d->slot15();
    unk1B0 = 0;
    unk1B1 = 0;
    unk1B3 = 0;
    unk1B2 = 0;
    unk1B4 = 0;
    unk1B8 = 0;
    currentShader = -1;
    currentPixelShader = 0;
    unk3C = 0;
    unk2F0 = 0;
    unk2F4 = 0;
    arr.unk8 = (arr.unk8 & 0x3fffffff) | 0x80000000;
    LoadShaders();
    vs.Reset();
    unk3FC = true;
}
