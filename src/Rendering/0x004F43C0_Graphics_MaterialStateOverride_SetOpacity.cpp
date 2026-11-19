namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    float* GetFloatParameter(void* name);
    void SetFloatParameter(void* name, float* value, bool flag);
};

class MaterialStateOverride {
public:
    int mode;
    int unk4[4];
    void* builtForTechnique;
    MaterialObjectInstance* instance;
    unsigned char dirty;
    unsigned char pad1d[3];
    int unk20[2];
    float* opacityValue;
    void SetOpacity(float opacity);
};
}

// FUNCTION: 0x004F43C0
void Graphics::MaterialStateOverride::SetOpacity(float opacity)
{
    if (opacityValue == 0) {
        static std::wstring s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
        if (opacityValue == 0) {
            instance->SetFloatParameter(&s_opacityMultiplierName, &opacity, false);
            opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
            return;
        }
    }
    *opacityValue = opacity;
}
