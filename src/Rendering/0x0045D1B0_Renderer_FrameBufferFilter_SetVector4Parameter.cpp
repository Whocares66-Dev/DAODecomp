namespace Graphics {
class MaterialObjectInstance {
public:
    void SetParameter(void* name, float* value, int flags);
    float* GetVector4Parameter(void* name);
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    float* SetVector4Parameter(void* name, float* initial);
private:
    int unk0;
    bool enabled4;
    bool enabled5;
    char pad6[0x2e];
    Graphics::MaterialObjectInstance* material34;
};
}

// FUNCTION: 0x0045D1B0
float* Renderer::FrameBufferFilter::SetVector4Parameter(void* name, float* initial)
{
    if (enabled4 && enabled5) {
        material34->SetParameter(name, initial, 0);
        return material34->GetVector4Parameter(name);
    }
    return 0;
}
