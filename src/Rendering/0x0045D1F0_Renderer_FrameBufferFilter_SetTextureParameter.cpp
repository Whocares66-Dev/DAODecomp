namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameterFromHandle(void* name, void* texture_handle);
    void* GetTextureParameter(void* name);
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    void* SetTextureParameter(void* name, void* texture_handle);
private:
    int unk0;
    bool enabled4;
    bool enabled5;
    char pad6[0x2e];
    Graphics::MaterialObjectInstance* material34;
};
}

// FUNCTION: 0x0045D1F0
void* Renderer::FrameBufferFilter::SetTextureParameter(void* name, void* texture_handle)
{
    if (enabled4 && enabled5) {
        material34->SetTextureParameterFromHandle(name, texture_handle);
        return material34->GetTextureParameter(name);
    }
    return 0;
}
