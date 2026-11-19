namespace Graphics {
struct MaterialObjectInstance {
    void* GetTextureParameter(void* name);
};
}

namespace Renderer {
struct FrameBufferFilter {
    char pad0[4];
    bool enabled;
    char pad5[0x2F];
    Graphics::MaterialObjectInstance* material;
    void* GetTextureParameter(void* name);
};
}

// FUNCTION: 0x0045D150
void* Renderer::FrameBufferFilter::GetTextureParameter(void* name)
{
    if (enabled) {
        return material->GetTextureParameter(name);
    }
    return 0;
}
