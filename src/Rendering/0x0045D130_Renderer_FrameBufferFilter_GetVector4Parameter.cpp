namespace Graphics {
class MaterialObjectInstance {
public:
    float* GetVector4Parameter(void* name);
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    float* GetVector4Parameter(void* name);
private:
    int unk0;
    bool enabled4;
    int pad8[11];
    Graphics::MaterialObjectInstance* material34;
};
}

// FUNCTION: 0x0045D130
float* Renderer::FrameBufferFilter::GetVector4Parameter(void* name)
{
    if (enabled4)
        return material34->GetVector4Parameter(name);
    return 0;
}
