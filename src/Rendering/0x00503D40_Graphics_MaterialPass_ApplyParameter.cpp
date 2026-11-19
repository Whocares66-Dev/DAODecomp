namespace Graphics {
void* __cdecl GetCurrentDriver();

class MaterialPass {
public:
    void* GetVertexShaderHandle();
    void* GetPixelShaderHandle();
    void ApplyParameter(void* binding, void* block);
};

class MaterialBinding {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Apply(void* vertexHandle, void* pixelHandle, void* block, void* driver);
};
}

// FUNCTION: 0x00503D40
void Graphics::MaterialPass::ApplyParameter(void* binding, void* block)
{
    void** vt = *(void***)binding;
    typedef void (__thiscall *ApplyFn)(void*, void*, void*, void*, void*);
    ((ApplyFn)vt[5])(binding, GetVertexShaderHandle(), GetPixelShaderHandle(), block, Graphics::GetCurrentDriver());
}
