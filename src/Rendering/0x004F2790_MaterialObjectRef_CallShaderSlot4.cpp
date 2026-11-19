class ShaderNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

class Stub {
public:
    Stub* GetDword_0x0();
    Stub* GetAddress_0x8();
};

class MaterialObjectRef {
public:
    int unk0;
    Stub inner;  // at +4
    void CallShaderSlot4();
};

// FUNCTION: 0x004F2790
void MaterialObjectRef::CallShaderSlot4()
{
    Stub* p = inner.GetDword_0x0();
    p = p->GetAddress_0x8();
    p = p->GetDword_0x0();
    ((ShaderNode*)p)->Slot4();
}
