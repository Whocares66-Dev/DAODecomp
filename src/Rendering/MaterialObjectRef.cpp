#include "PCH/GraphicsPCH.h"
#include "MaterialObjectRef.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialObjectInstance.h"

using Graphics::MaterialObject;

// From src/Rendering/0x004F2710_MaterialObjectRef_GetName.cpp
// FUNCTION: 0x004F2710
void *MaterialObjectRef::GetName()
{
    MaterialObject *p = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&unk4)->Get();
    return const_cast<ECBase::ECString *>(&p->GetName());
}

// From src/Rendering/0x004F2720_MaterialObjectRef_GetShaderPointer.cpp
// FUNCTION: 0x004F2720
void *MaterialObjectRef::GetShaderPointer()
{
    return reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&unk4)->Get()->GetMaterialHandle();
}

// From src/Rendering/0x004F2730_MaterialObjectRef_CallShaderSlot3.cpp
// FUNCTION: 0x004F2730
void MaterialObjectRef::CallShaderSlot3()
{
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    b->Get()->GetSerial();
}

// From src/Rendering/0x004F2750_MaterialObjectRef_SelectSemantic.cpp
// FUNCTION: 0x004F2750
bool MaterialObjectRef::SelectSemantic(void *name)
{
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    void *r = b->Get()->FindSemanticByName(name);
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
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    b->Get()->GetSemantics();
}

// From src/Rendering/0x004F27B0_MaterialObjectRef_FindSemantic.cpp
// FUNCTION: 0x004F27B0
Graphics::MaterialSemantic *Graphics::MaterialObjectInstance::FindSemantic(const ECBase::ECString &name)
{
    MaterialObject *a = materialObject.Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    return reinterpret_cast<Graphics::MaterialSemantic *>(
        b->Get()->FindSemanticByName(const_cast<ECBase::ECString *>(&name)));
}

// From src/Rendering/0x004F27D0_MaterialObjectRef_FindMaterialById.cpp
// FUNCTION: 0x004F27D0
void *MaterialObjectRef::FindMaterialById(int id)
{
    MaterialObject *a = reinterpret_cast<Multithreading::SynchSafePointer<MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    return b->Get()->FindSemanticById(id);
}

// From src/Rendering/0x004F2800_MaterialObjectRef_IsValid.cpp
// FUNCTION: 0x004F2800
bool MaterialObjectRef::IsValid() const
{
    return unk4 != 0;
}
