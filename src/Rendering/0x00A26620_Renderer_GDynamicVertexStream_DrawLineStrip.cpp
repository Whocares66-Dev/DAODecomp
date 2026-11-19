// Candidate for 0x00A26620 Renderer::GDynamicVertexStream::DrawLineStrip.

namespace Graphics {
class Driver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void DrawPrimitives(void* stream, int a, int b, int c, int d);
};
Driver* __cdecl GetCurrentDriver();
}

namespace Renderer {
class StreamBuffer {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(int count);
    virtual void v3();
    virtual void v4(int arg);
};

class GDynamicVertexStream {
public:
    char pad0[0x54];
    StreamBuffer* unk54;
    char pad1[0x8c - 0x58];
    int unk8C;
    void DrawLineStrip(int lineCount);
};
}

// FUNCTION: 0x00A26620
void Renderer::GDynamicVertexStream::DrawLineStrip(int lineCount)
{
    unk54->v4(0);
    unk54->v2(lineCount + 1);
    Graphics::Driver* drv = Graphics::GetCurrentDriver();
    drv->DrawPrimitives(unk54, 1, unk8C, 0, 0);
}
