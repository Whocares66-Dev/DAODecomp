namespace General {
struct SafePointer {
    void* Assign(void* target);
};
}

namespace Multithreading {
template<class T>
struct SynchSafePointer {
    SynchSafePointer(void* object = 0);
    ~SynchSafePointer();
    void* ptr;
};
}

class GTextureImplNode {
public:
    GTextureImplNode(void* list);
    virtual ~GTextureImplNode();
    char pad4[0x18];
};

namespace Renderer {
class GTextureD3D9Impl : public GTextureImplNode {
public:
    GTextureD3D9Impl(void* renderer);
    virtual ~GTextureD3D9Impl();
    int field_0x1C;
    int field_0x20;
    int field_0x24;
    float field_0x28;
    float field_0x2C;
    float field_0x30;
    float field_0x34;
    Multithreading::SynchSafePointer<int> field_0x38;
    int pad3C;
    void* field_0x40;
};
}

// FUNCTION: 0x00A27B60
Renderer::GTextureD3D9Impl::GTextureD3D9Impl(void* renderer)
    : GTextureImplNode((char*)renderer + 0x400), field_0x28(0.0f), field_0x2C(0.0f), field_0x30(1.0f), field_0x34(1.0f)
{
    field_0x1C = (int)renderer;
    field_0x24 = 0;
    field_0x20 = 0;
    ((General::SafePointer*)&field_0x38)->Assign(0);
    field_0x40 = 0;
}
