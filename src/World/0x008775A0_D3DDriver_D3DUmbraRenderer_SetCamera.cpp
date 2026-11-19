#include <windows.h>

struct Dev {
#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
    V10(a) V10(b) V10(c) V10(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual long __stdcall SetTransform(unsigned int state, const void* matrix);
};

void* __stdcall D3DXMatrixLookAtLH(void* out, const void* eye, const void* at, const void* up);

namespace D3DDriver {
struct D3DUmbraRenderer {
    virtual void vf0();
    virtual bool CreateQuery(unsigned int key);
    virtual void DestroyQuery(unsigned int key);
    virtual void BeginQuery(unsigned int key);
    virtual int EndQuery(unsigned int key);
    virtual void GetQueryResult();
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(void* query);
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up);
    virtual void DrawLine(void* from, void* to, void* color);
    virtual void FlushLines();

    Dev* device;
    void* vertexDeclaration;
};
}

// FUNCTION: 0x008775A0
void D3DDriver::D3DUmbraRenderer::SetCamera(void* unused, void* projection, void* eye, void* target, void* up)
{
    float m[16];
    ((float*)eye)[2] = ((float*)eye)[2] * -1.0;
    ((float*)target)[2] = ((float*)target)[2] * -1.0;
    ((float*)up)[2] = ((float*)up)[2] * -1.0;
    D3DXMatrixLookAtLH(m, eye, target, up);
    m[8] = m[8] * -1.0;
    m[9] = m[9] * -1.0;
    m[10] = m[10] * -1.0;
    m[11] = m[11] * -1.0;
    device->SetTransform(3, projection);
    device->SetTransform(2, m);
}
