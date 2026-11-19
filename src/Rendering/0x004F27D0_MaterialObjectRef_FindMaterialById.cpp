// Candidate for 0x004F27D0 MaterialObjectRef::FindMaterialById.

class Stub {
public:
    Stub* GetDword_0x0();
    Stub* GetAddress_0x8();
};

namespace Graphics {
class Material {
public:
    void* FindSemanticById(int id);
};
}

class MaterialObjectRef {
public:
    int unk0;
    Stub inner;  // at +4
    void* FindMaterialById(int id);
};

// FUNCTION: 0x004F27D0
void* MaterialObjectRef::FindMaterialById(int id)
{
    Stub* b = inner.GetDword_0x0()->GetAddress_0x8();
    return ((Graphics::Material*)b->GetDword_0x0())->FindSemanticById(id);
}
