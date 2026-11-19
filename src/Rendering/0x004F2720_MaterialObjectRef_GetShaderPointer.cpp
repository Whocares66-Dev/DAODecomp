// Candidate for 0x004F2720 MaterialObjectRef::GetShaderPointer. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
    int unk0;
    Stub* GetDword_0x0();
    void GetAddress_0x8();
};

class MaterialObjectRef {
public:
    int unk0;
    Stub shader;
    void GetShaderPointer();
};

// FUNCTION: 0x004F2720
void MaterialObjectRef::GetShaderPointer() {
    shader.GetDword_0x0()->GetAddress_0x8();
}
