#include <windows.h>

struct VElem {
    unsigned short stream;
    unsigned short offset;
    unsigned char type;
    unsigned char method;
    unsigned char usage;
    unsigned char usageIndex;
};

struct Dev {
#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
    V10(a) V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h)
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4(); virtual void i5();
    virtual long __stdcall CreateVertexDeclaration(const VElem* elems, void** decl);
};

namespace D3DDriver {
struct D3DUmbraRenderer {
    virtual void FlushLines();
    Dev* device;
    void* vertexDeclaration;

    void CreatePositionVertexDeclaration();
};
}

// FUNCTION: 0x008772A0
void D3DDriver::D3DUmbraRenderer::CreatePositionVertexDeclaration()
{
    VElem elems[2] = { {0, 0, 2, 0, 0, 0}, {0xff, 0, 0x11, 0, 0, 0} };
    device->CreateVertexDeclaration(elems, &vertexDeclaration);
}
