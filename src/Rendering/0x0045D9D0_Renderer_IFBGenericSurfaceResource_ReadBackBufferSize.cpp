// Candidate for 0x0045D9D0 Renderer::IFBGenericSurfaceResource::ReadBackBufferSize. Check: python tools/daocheck.py <this file>

struct Triple {
    int a;
    int b;
    int c;
};

namespace D3DDriver {
class D3DGraphicsDriverManager;
}

namespace Renderer {
class TripleSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual Triple* GetTriple(Triple* out);
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual Renderer::TripleSource* GetCurrent();
};
}

namespace Renderer {
class FrameBufferResource {
public:
    virtual void SetAttribute(int a) = 0;
    virtual void IsValid(int a) = 0;
    virtual void OnEvent(int a);
    virtual ~FrameBufferResource();
    virtual void BlendFrom(int a);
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
    virtual void SetAttribute(int a);
    virtual void SetFormat(int format);
    void ReadBackBufferSize();

    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    Triple cur;
};
}

// FUNCTION: 0x0045D9D0
void Renderer::IFBGenericSurfaceResource::ReadBackBufferSize()
{
    Triple buf;
    D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
    Renderer::TripleSource* s = m->GetCurrent();
    Triple* t = s->GetTriple(&buf);
    cur = *t;
    unk2C = cur.a;
    unk30 = cur.b;
    unk3C = 3;
}
