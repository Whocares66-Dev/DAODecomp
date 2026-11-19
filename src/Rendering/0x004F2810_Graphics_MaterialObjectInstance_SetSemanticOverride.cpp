namespace Graphics {
    struct Override {
        void* material;
        int clearAfterRender;
    };
    class MaterialObjectInstance {
    public:
        int pad0[0xf];
        Override ov;
        void SetSemanticOverride(void* material, int clearAfterRender);
    };
}

// FUNCTION: 0x004F2810
void Graphics::MaterialObjectInstance::SetSemanticOverride(void* mat, int clear)
{
    Override o;
    if (mat == 0) {
        o.clearAfterRender = 0;
        o.material = 0;
    } else {
        o.clearAfterRender = clear;
        o.material = mat;
    }
    ov = o;
}
