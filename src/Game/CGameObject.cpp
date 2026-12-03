#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Gff4/Template.h"   // verified class header (tools/adopt.py)

namespace Gff4
{
}

// From src/Game/0x006042C0_CGameObject_ReadFields.cpp
// FUNCTION: 0x006042C0
int CGameObject::ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int flags)
{
    return 1;
}

// From src/Game/0x00A57F70_CGameObject_GetDebugString.cpp
// FUNCTION: 0x00A57F70
void CGameObject::GetDebugString(void *outString)
{
    if (AsModule())
    {
        ((ECBase::ECString *)outString)->Assign(L"CModule");
        return;
    }
    if (AsArea())
    {
        ((ECBase::ECString *)outString)->Assign(L"CArea");
        return;
    }
    if (GetCreature())
    {
        ((ECBase::ECString *)outString)->Assign(L"CCreature");
        return;
    }
    if (AsItem())
    {
        ((ECBase::ECString *)outString)->Assign(L"CItem");
        return;
    }
    if (AsTrigger())
    {
        ((ECBase::ECString *)outString)->Assign(L"CTrigger");
        return;
    }
    if (AsWayPoint())
    {
        ((ECBase::ECString *)outString)->Assign(L"CWaypoint");
        return;
    }
    if (AsProjectile())
    {
        ((ECBase::ECString *)outString)->Assign(L"CProjectile");
        return;
    }
    if (AsPlaceable())
    {
        ((ECBase::ECString *)outString)->Assign(L"CPlaceable");
        return;
    }
    if (AsAreaOfEffectObject())
    {
        ((ECBase::ECString *)outString)->Assign(L"CAreaOfEffectObject");
        return;
    }
    if (AsVisualEffect())
    {
        ((ECBase::ECString *)outString)->Assign(L"CCVisualEffect");
        return;
    }
    if (AsObject())
    {
        ((ECBase::ECString *)outString)->Assign(L"CCObject");
        return;
    }
    ((ECBase::ECString *)outString)->Assign(L"CGameObject");
}

// From src/Game/0x00A581F0_CGameObject_IsOfTypeMask.cpp
// FUNCTION: 0x00A581F0
bool CGameObject::IsOfTypeMask(unsigned int mask)
{
    return ((1u << (typeId - 1)) & mask) != 0;
}

// From src/Game/0x00A58230_CGameObject_CGameObject.cpp
// FUNCTION: 0x00A58230
CGameObject::~CGameObject()
{
}

// From src/Game/0x00A58240_CGameObject_CGameObject.cpp
// FUNCTION: 0x00A58240
CGameObject::CGameObject(unsigned char objectType, unsigned int objectId) : CGameObject_data(0u)
{
    CGameObject_data.Set(objectId);
    this->objectType = objectType;
}

// From src/Game/0x00A582C0_CGameObject_SaveToStruct.cpp
// FUNCTION: 0x00A582C0
void CGameObject::SaveToStruct(void *saveBlock)
{
    int value = CGameObject_data.Get();
    ((Gff4::BlockRef *)saveBlock)->SetInt32(0x17, &value);
}

namespace
{
}

// From src/Game/0x00A582E0_CGameObject_DefineObjectIdField.cpp
// FUNCTION: 0x00A582E0
void CGameObject::DefineObjectIdField(void *saveTemplate)
{
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddSaveField)(unsigned int, Gff4::FieldType);
    AddField addField = &Gff4::Template::AddField;
    Gff4::Template *schema = static_cast<Gff4::Template *>(saveTemplate);
    (schema->*reinterpret_cast<AddSaveField>(addField))(0x17, Gff4::FieldType(5));
}

// Slot 7: not a module (0x004137B0, the shared "return 0").
int CGameObject::AsModule()
{
    return 0;
}
