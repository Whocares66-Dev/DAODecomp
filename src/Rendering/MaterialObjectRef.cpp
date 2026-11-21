#include "../../include/MaterialObjectRef.h"
#include "Graphics/Material.h"  // verified class header (tools/adopt.py)

class VShader {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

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

class ShaderNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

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

namespace Graphics {

}

// From src/Rendering/0x004F2710_MaterialObjectRef_GetName.cpp
// FUNCTION: 0x004F2710
void* MaterialObjectRef::GetName()
{
    Stub* p = inner.GetDword_0x0();
    return p->GetAddress_0x1C();
}

// From src/Rendering/0x004F2720_MaterialObjectRef_GetShaderPointer.cpp
// FUNCTION: 0x004F2720
void MaterialObjectRef::GetShaderPointer() {
    shader.GetDword_0x0()->GetAddress_0x8();
}

// From src/Rendering/0x004F2730_MaterialObjectRef_CallShaderSlot3.cpp
// FUNCTION: 0x004F2730
void MaterialObjectRef::CallShaderSlot3()
{
    Stub* a = inner.GetDword_0x0();
    Stub* b = a->GetAddress_0x8();
    VShader* v = reinterpret_cast<VShader*>(b->GetDword_0x0());
    v->Slot3();
}

// From src/Rendering/0x004F2750_MaterialObjectRef_SelectSemantic.cpp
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

// From src/Rendering/0x004F2790_MaterialObjectRef_CallShaderSlot4.cpp
// FUNCTION: 0x004F2790
void MaterialObjectRef::CallShaderSlot4()
{
    Stub* p = inner.GetDword_0x0();
    p = p->GetAddress_0x8();
    p = p->GetDword_0x0();
    ((ShaderNode*)p)->Slot4();
}

// From src/Rendering/0x004F27B0_MaterialObjectRef_FindSemantic.cpp
// FUNCTION: 0x004F27B0
void* MaterialObjectRef::FindSemantic(void* name)
{
    Stub* a = inner.GetDword_0x0();
    Stub* b = a->GetAddress_0x8();
    SemanticTable* c = b->Get();
    return c->FindSemantic(name);
}

// From src/Rendering/0x004F27D0_MaterialObjectRef_FindMaterialById.cpp
// FUNCTION: 0x004F27D0
void* MaterialObjectRef::FindMaterialById(int id)
{
    Stub* b = inner.GetDword_0x0()->GetAddress_0x8();
    return ((Graphics::Material*)b->GetDword_0x0())->FindSemanticById(id);
}

// From src/Rendering/0x004F2800_MaterialObjectRef_IsValid.cpp
// FUNCTION: 0x004F2800
bool MaterialObjectRef::IsValid() const {
    return unk4 != 0;
}

