// Candidate for 0x00A26EC0 Renderer::GDynamicVertexStream::DrawBitmaps.

namespace Renderer {
class StreamBuffer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int count);
    virtual void vf0C();
    virtual void vf10(int flag);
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
    virtual void DrawBatch(Renderer::StreamBuffer* buffer, int primType, int unk, int a, int b);
};

GraphicsDriver* __cdecl GetCurrentDriver();
}

namespace Renderer {
class GDynamicVertexStream {
public:
    char pad0[0x48];
    StreamBuffer* unk48;
    char pad1[0x8C - 0x4C];
    int unk8C;
    void* LockVertices(int count, int stride);
    void UnlockVertices();
    void DrawBitmaps(void* bitmapDescs, int start, int count);
};
}

__forceinline int Limit(int a, int b) { return b < a ? b : a; }

// FUNCTION: 0x00A26EC0
void Renderer::GDynamicVertexStream::DrawBitmaps(void* bitmapDescs, int start, int count)
{
    int n = 0;
    int k = 0;
    int i = 0;
    if (0 < count) {
        do {
            n = Limit(0x480, (count - i) * 6);
            void* verts = LockVertices(n, 0x14);
            if (verts == 0) {
                return;
            }
            k = 0;
            if (0 < n) {
                float* s = (float*)bitmapDescs + (start + i) * 9 + 1;
                volatile float* o = (volatile float*)verts + 7;
                do {
                    if (i >= count) {
                        break;
                    }
                    struct {float x,y,z;} temp;
                    temp.x = s[0];
                    int t = *(int*)&s[7];
                    temp.y = s[3];
                    temp.z = s[4];
                    o[-7] = s[-1];
                    o[-6] = temp.x;
                    o[-5] = temp.y;
                    o[-4] = temp.z;
                    *(volatile int*)&o[-3] = t;

                    temp.z = s[0];
                    t = *(int*)&s[7];
                    temp.y = s[5];
                    temp.x = s[4];
                    float a4 = s[1];
                    o[-2] = a4;
                    o[-1] = temp.z;
                    o[0] = temp.y;
                    o[1] = temp.x;
                    *(volatile int*)&o[2] = t;

                    temp.z = s[2];
                    t = *(int*)&s[7];
                    temp.y = s[3];
                    temp.x = s[6];
                    o[3] = s[-1];
                    o[4] = temp.z;
                    o[5] = temp.y;
                    o[6] = temp.x;
                    *(volatile int*)&o[7] = t;

                    temp.z = s[2];
                    t = *(int*)&s[7];
                    temp.y = s[3];
                    temp.x = s[6];
                    o[8] = s[-1];
                    o[9] = temp.z;
                    o[10] = temp.y;
                    o[11] = temp.x;
                    *(volatile int*)&o[12] = t;

                    temp.z = s[0];
                    t = *(int*)&s[7];
                    temp.y = s[5];
                    temp.x = s[4];
                    o[13] = s[1];
                    o[14] = temp.z;
                    o[15] = temp.y;
                    o[16] = temp.x;
                    *(volatile int*)&o[17] = t;

                    t = *(int*)&s[7];
                    temp.z = s[2];
                    k = k + 6;
                    i = i + 1;
                    temp.y = s[5];
                    temp.x = s[6];
                    o[18] = s[1];
                    o[19] = temp.z;
                    o[20] = temp.y;
                    o[21] = temp.x;
                    *(volatile int*)&o[22] = t;
                    s = s + 9;
                    o = o + 30;
                } while (k < n);
            }
            UnlockVertices();
            if (k != 0) {
                StreamBuffer* buf = unk48;
                buf->vf10(0);
                buf->vf08(k);
                Graphics::GraphicsDriver* drv = Graphics::GetCurrentDriver();
                drv->DrawBatch(buf, 1, unk8C, 0, 0);
            }
        } while (i < count);
    }
}


