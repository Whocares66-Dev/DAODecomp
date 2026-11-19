namespace Graphics {
class MaterialObjectInstance {
public:
    void SetFloatParameter(void* name, float* value, bool flag);
    float* GetFloatParameter(void* name);
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    float* SetFloatParameter(void* name, float initial);
private:
    int unk0;
    bool enabled4;
    bool enabled5;
    char pad6[0x2e];
    Graphics::MaterialObjectInstance* material34;
};
}

// FUNCTION: 0x0045D170
float* Renderer::FrameBufferFilter::SetFloatParameter(void* name, float initial)
{
    if (enabled4 && enabled5) {
        material34->SetFloatParameter(name, &initial, false);
        return material34->GetFloatParameter(name);
    }
    return 0;
}
