#include "MaterialObjectRef.h"
#include "Graphics/Material.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialObjectInstance.h"

using Graphics::MaterialObject;

class VShader
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

class Shader
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void *FindSemantic(void *name);
};

class ShaderNode
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

class SemanticTable
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void *FindSemantic(void *name);
};

namespace Graphics
{
}

// From src/Rendering/0x004F2710_MaterialObjectRef_GetName.cpp
// FUNCTION: 0x004F2710
void *MaterialObjectRef::GetName()
{
    MaterialObject *p = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&inner)->Get();
    return const_cast<ECBase::ECString *>(&p->GetName());
}

// From src/Rendering/0x004F2720_MaterialObjectRef_GetShaderPointer.cpp
// FUNCTION: 0x004F2720
void MaterialObjectRef::GetShaderPointer()
{
    reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&shader)->Get()->GetMaterialHandle();
}

// From src/Rendering/0x004F2730_MaterialObjectRef_CallShaderSlot3.cpp
// FUNCTION: 0x004F2730
void MaterialObjectRef::CallShaderSlot3()
{
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&inner)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    VShader *v = reinterpret_cast<VShader *>(b->Get());
    v->Slot3();
}

// From src/Rendering/0x004F2750_MaterialObjectRef_SelectSemantic.cpp
// FUNCTION: 0x004F2750
bool MaterialObjectRef::SelectSemantic(void *name)
{
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&inner)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    Shader *s = (Shader *)b->Get();
    void *r = s->FindSemantic(name);
    if (r != 0)
    {
        unkResult = r;
        return true;
    }
    return false;
}

// From src/Rendering/0x004F2790_MaterialObjectRef_CallShaderSlot4.cpp
// FUNCTION: 0x004F2790
void MaterialObjectRef::CallShaderSlot4()
{
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&inner)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    ((ShaderNode *)b->Get())->Slot4();
}

// From src/Rendering/0x004F27B0_MaterialObjectRef_FindSemantic.cpp
// FUNCTION: 0x004F27B0
Graphics::MaterialSemantic *Graphics::MaterialObjectInstance::FindSemantic(const ECBase::ECString &name)
{
    MaterialObject *a = materialObject.Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    SemanticTable *c = (SemanticTable *)b->Get();
    return reinterpret_cast<Graphics::MaterialSemantic *>(c->FindSemantic(const_cast<ECBase::ECString *>(&name)));
}

// From src/Rendering/0x004F27D0_MaterialObjectRef_FindMaterialById.cpp
// FUNCTION: 0x004F27D0
void *MaterialObjectRef::FindMaterialById(int id)
{
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&inner)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    return b->Get()->FindSemanticById(id);
}

// From src/Rendering/0x004F2800_MaterialObjectRef_IsValid.cpp
// FUNCTION: 0x004F2800
bool MaterialObjectRef::IsValid() const
{
    return unk4 != 0;
}
