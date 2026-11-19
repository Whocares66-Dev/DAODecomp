namespace Graphics {

class VertexParams {
public:
    virtual void unkSlot00();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void ApplyParameters(void* visitor);
};

class MaterialVertexShader {
public:
    char pad0[0x34];
    VertexParams* unk34;
    void ApplyParameters(void* arg);
};

}

// FUNCTION: 0x004FD0F0
void Graphics::MaterialVertexShader::ApplyParameters(void* arg)
{
    if (unk34 != 0) {
        unk34->ApplyParameters(arg);
    }
}
