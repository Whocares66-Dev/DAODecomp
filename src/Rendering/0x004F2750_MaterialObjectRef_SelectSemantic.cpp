// Candidate for 0x004F2750 MaterialObjectRef::SelectSemantic. Check: python tools/daocheck.py <this file>

class Shader {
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
};

class MaterialObjectRef {
public:
    int unk0;
    Stub inner;  // at +4
    int unk8;
    void* unkResult;  // at +0xc
    bool SelectSemantic(void* name);
};

// FUNCTION: 0x004F2750
bool MaterialObjectRef::SelectSemantic(void* name)
{
    Stub* a = inner.GetDword_0x0();
    Stub* b = a->GetAddress_0x8();
    Shader* s = (Shader*)b->GetDword_0x0();
    void* r = s->FindSemantic(name);
    if (r != 0) {
        unkResult = r;
        return true;
    }
    return false;
}
