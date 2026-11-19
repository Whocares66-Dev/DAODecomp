// Candidate for 0x004F2710 MaterialObjectRef::GetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
    Stub* GetDword_0x0();
    void* GetAddress_0x1C();
};

class MaterialObjectRef {
public:
    int unk0;
    Stub inner;  // at +4
    void* GetName();
};

// FUNCTION: 0x004F2710
void* MaterialObjectRef::GetName()
{
    Stub* p = inner.GetDword_0x0();
    return p->GetAddress_0x1C();
}
