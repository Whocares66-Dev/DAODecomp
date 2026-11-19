// Candidate for 0x00A27950 Renderer::GTextureD3D9Impl::GetFormat. Check: python tools/daocheck.py <this file>

struct GTextureInner {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int GetFormat();
};

namespace Renderer {
struct GTextureD3D9Impl {
    int pad0[0x10];
    GTextureInner* field_0x40;
    int GetFormat();
};
}

// FUNCTION: 0x00A27950
int Renderer::GTextureD3D9Impl::GetFormat()
{
    if (field_0x40 != 0)
        return field_0x40->GetFormat();
    return -1;
}
