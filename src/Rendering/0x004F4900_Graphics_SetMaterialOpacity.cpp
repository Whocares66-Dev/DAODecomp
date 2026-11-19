class Graphics {
public:
    struct MaterialStateOverride {
        void SetOpacity(float opacity);
    };
    int unk0;
    char pad4[0x18];
    bool unk1C;
    bool SetMaterialOpacity(int id, float opacity);
};

// FUNCTION: 0x004F4900
bool Graphics::SetMaterialOpacity(int id, float opacity)
{
    if (id == unk0) {
        if (opacity >= 0.0f)
            ((MaterialStateOverride*)this)->SetOpacity(opacity);
        unk1C = true;
        return true;
    }
    return false;
}
