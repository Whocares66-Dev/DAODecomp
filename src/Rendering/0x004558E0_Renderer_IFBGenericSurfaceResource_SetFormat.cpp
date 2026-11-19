// Candidate for 0x004558E0 Renderer::IFBGenericSurfaceResource::SetFormat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class FrameBufferResource {
public:
    virtual void SetAttribute() = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();

    int kind;
    int exposeMode;
    int nameStorage[7];
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
};
}

namespace Renderer {
class IFBGenericSurfaceResource : public FrameBufferResource {
public:
    virtual void SetAttribute();
    virtual void SetFormat(int format);

    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
};
}

// FUNCTION: 0x004558E0
void Renderer::IFBGenericSurfaceResource::SetFormat(int format)
{
    unk3C = format;
}
