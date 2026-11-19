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
    void End();
};
}

// FUNCTION: 0x004F3200
void Graphics::MaterialStateOverride::End()
{
    mode = 6;
    dirty = 0;
    if (opacityValue == 0) {
        static std::wstring s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
    }
    if (opacityValue != 0) {
        *opacityValue = 1.0f;
    }
}
