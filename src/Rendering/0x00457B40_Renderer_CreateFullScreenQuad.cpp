// Candidate for 0x00457B40 Renderer::CreateFullScreenQuad.

#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

}

namespace std {
template<class T> class vector {
public:
    void* proxy; T* first; T* last; T* end;
    vector() {}
    vector(unsigned int count);
    void push_back(const T* value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class Driver {
public:
    virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
    virtual void slot4();  virtual void slot5();
    virtual void slot6(int* out);
    virtual void slot7();  virtual void slot8();  virtual void slot9();  virtual void slot10();
    virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
    virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18();
    virtual void slot19(); virtual void slot20();
    virtual void* slot21(float* verts, int size, int a, int b, int c, int d);
    virtual void slot22(); virtual void slot23(); virtual void slot24();
    virtual void* slot25(void* elems, int a, int b, int c, void* out, int d);
};
}

class Renderer {
public:
    class FrameBufferEffects {
    public:
        static Graphics::Driver* s_driver;
        static void* s_fullScreenQuad;
        static void* s_fullScreenQuadVertexBuffer;
    };
    static void CreateFullScreenQuad();
};

// FUNCTION: 0x00457B40
void Renderer::CreateFullScreenQuad()
{
    if ((int)FrameBufferEffects::s_fullScreenQuad == 0) {
        float v[20];
        GraphicsStructures::VertexElement elems[3];
        int zero = 0;
        elems[0].unk8 = 2;
        elems[0].usage = zero;
        elems[0].unk14 = zero;
        elems[0].unk4 = zero;
        elems[0].stream = zero;
        elems[0].usageIndex = zero;
        elems[1].unk8 = 1;
        elems[1].usage = 5;
        elems[1].unk4 = 0xc;
        elems[1].unk14 = zero;
        elems[1].stream = zero;
        elems[1].usageIndex = zero;
        elems[2].stream = -1;

        struct { unsigned int x,y,z; } dims;
        FrameBufferEffects::s_driver->slot6((int*)&dims);
        float fw = (float)dims.x;
        float halfW = (float)(0.5 / fw);
        float fh = (float)dims.y;
        float halfH = (float)(0.5 / fh);
        v[0] = -(1.0f / fw + 1.0f);
        v[1] = 1.0f / fh + 1.0f;
        v[2] = 0.0f;
        v[3] = halfW;
        v[4] = halfH;
        v[5] = -(1.0f / fw + 1.0f);
        v[6] = -(1.0f / fh + 1.0f);
        v[7] = 0.0f;
        v[8] = halfW;
        v[9] = halfH + 1.0f;
        v[10] = 1.0f / fw + 1.0f;
        v[11] = 1.0f / fh + 1.0f;
        v[12] = 0.0f;
        v[13] = halfW + 1.0f;
        v[14] = halfH;
        v[15] = 1.0f / fw + 1.0f;
        v[16] = -(1.0f / fh + 1.0f);
        v[17] = 0.0f;
        v[18] = halfW + 1.0f;
        v[19] = halfH + 1.0f;

        void* vb = FrameBufferEffects::s_driver->slot21(v, 0x50, 2, 1, 0, 0);
        FrameBufferEffects::s_fullScreenQuadVertexBuffer = vb;

        std::vector<void*> list(0);
        struct { void* buffer; int offset, stream, stride; } binding;
        binding.buffer = FrameBufferEffects::s_fullScreenQuadVertexBuffer; binding.stream = 0; binding.offset = 0; binding.stride = 20;
        list.push_back((void* const*)&binding);

        FrameBufferEffects::s_fullScreenQuad =
            FrameBufferEffects::s_driver->slot25(&list, 4, 1, 0, &elems, 0);
    }
}
