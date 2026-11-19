namespace Graphics {
class MaterialObjectInstance {
public:
    float* GetFloatParameter(void* name);
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    char pad0[4];
    bool enabled;   // +0x04
    char pad1[0x2f];
    Graphics::MaterialObjectInstance* material; // +0x34
    float* GetFloatParameter(void* name);
};
}

// FUNCTION: 0x0045D110
float* Renderer::FrameBufferFilter::GetFloatParameter(void* name)
{
    if (this->enabled)
        return this->material->GetFloatParameter(name);
    return 0;
}
