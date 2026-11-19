#include <windows.h>

struct Dev {
#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
    V10(a) V10(b) V10(c) V10(d) V10(e)
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value);
    V10(g) V10(h) V10(i)
    virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3();
    virtual long __stdcall SetVertexShader(void* shader);
    V10(k)
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual long __stdcall SetPixelShader(void* shader);
};

struct Unk {
    virtual void u0();
    virtual void u1();
    virtual unsigned long __stdcall Release();
};

extern Unk* g_umbraSavedVertexShader;
extern Unk* g_umbraSavedPixelShader;

namespace D3DDriver {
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
    char pad0[0x50 - 8];
    unsigned int savedRenderStates[8];
};
}

// FUNCTION: 0x008774A0
void D3DDriver::D3DUmbraRenderer::EndBatch()
{
    device->SetRenderState(0xe, savedRenderStates[0]);
    device->SetRenderState(8, savedRenderStates[1]);
    device->SetRenderState(0xa8, savedRenderStates[2]);
    device->SetRenderState(0x16, savedRenderStates[3]);
    device->SetRenderState(7, savedRenderStates[4]);
    device->SetRenderState(0x1b, savedRenderStates[5]);
    device->SetRenderState(0x34, savedRenderStates[6]);
    device->SetRenderState(0xf, savedRenderStates[7]);
    device->SetVertexShader(g_umbraSavedVertexShader);
    device->SetPixelShader(g_umbraSavedPixelShader);
    if (g_umbraSavedVertexShader != 0) {
        g_umbraSavedVertexShader->Release();
    }
    if (g_umbraSavedPixelShader != 0) {
        g_umbraSavedPixelShader->Release();
    }
}
