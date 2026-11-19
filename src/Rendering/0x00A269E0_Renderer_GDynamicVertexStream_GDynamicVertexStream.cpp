namespace Renderer {
class GDynamicVertexStream {
public:
    char pad0[0x24];
    int unk24;
    int unk28;
    char pad1[0x54 - 0x2c];
    int unk54;
    void ResetSizes();
    ~GDynamicVertexStream();
};
}

namespace Graphics {
void* GetSubmitDriver();
}

class SubmitDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c(int a);
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c(int a);
};

// FUNCTION: 0x00A269E0
Renderer::GDynamicVertexStream::~GDynamicVertexStream()
{
    ResetSizes();
    int* p = (int*)((char*)this + 0x34);
    int n = 4;
    do {
        void* d = Graphics::GetSubmitDriver();
        ((SubmitDriver*)d)->vf6c(p[13]);
        d = Graphics::GetSubmitDriver();
        ((SubmitDriver*)d)->vf6c(p[0]);
        d = Graphics::GetSubmitDriver();
        ((SubmitDriver*)d)->vf6c(p[4]);
        p = p + 1;
        n = n - 1;
    } while (n != 0);
    void* d = Graphics::GetSubmitDriver();
    ((SubmitDriver*)d)->vf6c(unk54);
    d = Graphics::GetSubmitDriver();
    ((SubmitDriver*)d)->vf5c(unk24);
    d = Graphics::GetSubmitDriver();
    ((SubmitDriver*)d)->vf5c(unk28);
}
