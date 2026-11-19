// Candidate for 0x004F2800 MaterialObjectRef::IsValid. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MaterialObjectRef {
public:
    int unk0;
    int unk4;
    bool IsValid() const;
};

// FUNCTION: 0x004F2800
bool MaterialObjectRef::IsValid() const {
    return unk4 != 0;
}
