#include <string.h>

extern unsigned char DAT_00c4bde4;

namespace Renderer {
class StreamBuffer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int);
    virtual void vf0C();
    virtual void vf10(int);
    virtual void vf14();
    virtual void vf18(int);
    virtual void vf1C();
    virtual void vf20(int);
    virtual void vf24();
    virtual void vf28(int);
};

}
namespace Graphics {
class GraphicsDriver {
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
    virtual void DrawBatch(Renderer::StreamBuffer* a, int b, int c, int d, int e);
};

    GraphicsDriver* __cdecl GetCurrentDriver();
}

namespace Renderer {
class GDynamicVertexStream {
public:
    int unk00;
    int unk04;
    int unk08;
    void* unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    char pad1[0x44 - 0x38];
    int unk44;
    char pad2[0x58 - 0x48];
    int unk58;
    char pad3[0x68 - 0x5C];
    int unk68;
    char pad4[0x78 - 0x6C];
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    unsigned char unk88;
    unsigned char unk89;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    void* LockVertices(int count, int stride);
    void UnlockVertices();
    void* LockIndices(int count);
    void UnlockIndices();
    void CopyIndexedTriangles(void* dest, int baseVertex, int stride, int firstIndex, int triangleCount);
    void DrawIndexedPrimitive();
};
}

__forceinline int Limit(int a, int b) { return a < b ? a : b; }

// FUNCTION: 0x00A26BE0
void Renderer::GDynamicVertexStream::DrawIndexedPrimitive()
{
    Renderer::StreamBuffer* piVar7 = 0;
    int done;
    int n;
    if (DAT_00c4bde4 == 0 || unk2C == 0 || unk30 == 0) {
        int mode = unkAC;
        if (mode == 1) {
            piVar7 = (Renderer::StreamBuffer*)(&unk34)[unk20];
            piVar7->vf10(unk98);
            piVar7->vf28(unk9C);
            piVar7->vf20(unkA0);
            piVar7->vf18((int)((unsigned)unk90 >> 1) + unkA4);
            piVar7->vf08(unkA8 * 3);
        }
        else if (mode == 3) {
            piVar7 = (Renderer::StreamBuffer*)(&unk44)[unk20];
            done = 0;
            int total = unkA8;
            if (0 < total) {
                do {
                    int limit = unkB0;
                    n = Limit(total - done, limit);
                    void* p = LockVertices(n * 3, unk14);
                    if (p == 0) {
                        return;
                    }
                    CopyIndexedTriangles(p, unk98, unk14, done * 3 + unkA4, n);
                    UnlockVertices();
                    piVar7->vf10(0);
                    piVar7->vf08(n * 3);
                    total = unkA8;
                    done += n;
                } while (done < total);
            }
        }
        else if (mode == 2) {
            piVar7 = (Renderer::StreamBuffer*)(&unk34)[unk20];
            int total = unkA8;
            done = 0;
            if (0 < total) {
                do {
                    n = Limit(total - done, unkB0);
                    void* p = LockIndices(n * 3);
                    if (p == 0) {
                        return;
                    }
                    memcpy(p, (char*)unk0C + (unkA4 + done * 3) * 2, n * 6);
                    UnlockIndices();
                    piVar7->vf10(unk98);
                    piVar7->vf28(unk9C);
                    piVar7->vf20(unkA0);
                    piVar7->vf18((int)((unsigned)unk90 >> 1));
                    piVar7->vf08(n * 3);
                    total = unkA8;
                    done += n;
                } while (done < total);
            }
        }
    }
    else {
        piVar7 = (Renderer::StreamBuffer*)(&unk68)[unk20];
        piVar7->vf10(unk98);
        piVar7->vf28(unk9C);
        piVar7->vf20(unkA0);
        piVar7->vf18(unkA4);
        piVar7->vf08(unkA8 * 3);
        ((int*)unk2C)[3] = (&unk58)[unk20];
    }

    if (DAT_00c4bde4 == 0 || unk2C == 0 || unk30 == 0) {
        Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->DrawBatch(piVar7, 1, unk8C, 0, 0);
    }
    else if ((&unk58)[unk20] != 0 && 0 < unkA0) {
        Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->DrawBatch(piVar7, 1, 0, unk2C, unk30);
        return;
    }
    return;
}
