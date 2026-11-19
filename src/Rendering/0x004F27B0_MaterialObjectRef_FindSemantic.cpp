class SemanticTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void* FindSemantic(void* name);
};

class Stub {
public:
    Stub* GetDword_0x0();
    Stub* GetAddress_0x8();
    SemanticTable* Get();
};

class MaterialObjectRef {
public:
    int unk0;
    Stub inner;  // at +4
    void* FindSemantic(void* name);
};

// FUNCTION: 0x004F27B0
void* MaterialObjectRef::FindSemantic(void* name)
{
    Stub* a = inner.GetDword_0x0();
    Stub* b = a->GetAddress_0x8();
    SemanticTable* c = b->Get();
    return c->FindSemantic(name);
}
