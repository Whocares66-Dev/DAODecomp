namespace Graphics {
class MaterialObjectInstance {
public:
    void SetInstanceOverride(void* override, int clearAfterRender);
};

class RenderObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual MaterialObjectInstance* GetMaterialObjectInstance();
};
}

namespace Renderer {
class SOMaterialObjectInstanceOverride {
public:
    char pad0[0xc];
    void* instanceOverride;
    bool enabled;
    void ExecuteOnObject(void* object);
};
}

// FUNCTION: 0x0046F360
void Renderer::SOMaterialObjectInstanceOverride::ExecuteOnObject(void* object)
{
    Graphics::MaterialObjectInstance* inst =
        ((Graphics::RenderObject*)object)->GetMaterialObjectInstance();
    if (this->enabled && inst != 0) {
        inst->SetInstanceOverride(this->instanceOverride, 1);
    }
}
