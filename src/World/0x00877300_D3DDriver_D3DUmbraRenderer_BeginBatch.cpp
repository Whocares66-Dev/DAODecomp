#include <windows.h>

struct Dev {
#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
    V10(a) V10(b) V10(c) V10(d) V10(e)
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value);
    virtual long __stdcall GetRenderState(unsigned int state, unsigned int* value);
    virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4(); virtual void g5(); virtual void g6(); virtual void g7(); virtual void g8(); virtual void g9();
    V10(h)
    V10(i)
    virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3();
    virtual long __stdcall SetVertexShader(void* shader);
    virtual long __stdcall GetVertexShader(void** shader);
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4(); virtual void k5(); virtual void k6(); virtual void k7(); virtual void k8(); virtual void k9();
    virtual void m0(); virtual void m1(); virtual void m2();
    virtual long __stdcall SetPixelShader(void* shader);
    virtual long __stdcall GetPixelShader(void** shader);
};

namespace D3DDriver {
class D3DStateCache {
public:
    void SetVertexDeclaration(void* declaration, bool force);
};

struct D3DGraphicsDriver {
    char pad0[0x1ac];
    D3DStateCache stateCache;
};

class D3DUmbraRenderer {
public:
    virtual ~D3DUmbraRenderer();
    virtual bool CreateQuery(unsigned int key);
    virtual void DestroyQuery(unsigned int key);
    virtual void BeginQuery(unsigned int key);
    virtual int EndQuery(unsigned int key);
    virtual bool GetQueryResult(unsigned int key, void* data, bool flush);
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(void* query);
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up);
    virtual void DrawLine(void* from, void* to, void* color);
    virtual void FlushLines();

    Dev* device;
    void* vertexDeclaration;
    char pad0[0x4c - 0xc];
    D3DGraphicsDriver* driver;
    unsigned int savedRenderStates[8];
};
}

extern void* g_umbraSavedVertexShader;
extern void* g_umbraSavedPixelShader;

// FUNCTION: 0x00877300
void D3DDriver::D3DUmbraRenderer::BeginBatch()
{
    device->GetRenderState(0xe, &savedRenderStates[0]);
    device->GetRenderState(8, &savedRenderStates[1]);
    device->GetRenderState(0xa8, &savedRenderStates[2]);
    device->GetRenderState(0x16, &savedRenderStates[3]);
    device->GetRenderState(7, &savedRenderStates[4]);
    device->GetRenderState(0x1b, &savedRenderStates[5]);
    device->GetRenderState(0x34, &savedRenderStates[6]);
    device->GetRenderState(0xf, &savedRenderStates[7]);
    device->SetRenderState(0xe, 0);
    device->SetRenderState(8, 3);
    device->SetRenderState(0xa8, 0);
    device->SetRenderState(0x16, 1);
    device->SetRenderState(7, 1);
    device->SetRenderState(0x1b, 0);
    device->SetRenderState(0x34, 0);
    device->SetRenderState(0xf, 0);
    device->GetVertexShader((void**)&g_umbraSavedVertexShader);
    device->GetPixelShader((void**)&g_umbraSavedPixelShader);
    device->SetVertexShader(0);
    device->SetPixelShader(0);
    driver->stateCache.SetVertexDeclaration(vertexDeclaration, false);
}
