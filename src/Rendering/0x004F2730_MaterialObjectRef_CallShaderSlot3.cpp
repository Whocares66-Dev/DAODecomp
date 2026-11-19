class VShader {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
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
    void CallShaderSlot3();
};

// FUNCTION: 0x004F2730
void MaterialObjectRef::CallShaderSlot3()
{
    Stub* a = inner.GetDword_0x0();
    Stub* b = a->GetAddress_0x8();
    VShader* v = reinterpret_cast<VShader*>(b->GetDword_0x0());
    v->Slot3();
}
