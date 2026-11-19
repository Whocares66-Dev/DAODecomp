namespace Graphics {
    struct Override {
        void* material;
        int clearAfterRender;
    };
    class MaterialObjectInstance {
    public:
        int pad0[0x44 / 4];
        Override ov;
        void SetInstanceOverride(void* instance, int clearAfterRender);
    };
}

// FUNCTION: 0x004F2830
void Graphics::MaterialObjectInstance::SetInstanceOverride(void* instance, int clearAfterRender)
{
    Override o;
    if (instance == 0) {
        o.clearAfterRender = 0;
        o.material = instance;
    } else {
        o.clearAfterRender = clearAfterRender;
        o.material = instance;
    }
    ov = o;
}
