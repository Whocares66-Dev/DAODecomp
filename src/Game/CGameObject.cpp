// The original translation unit of the object 0x00A57F70..0x00A58300 (tools/tu_map.py), functions in exe order.

#include "PCH/CorePCH.h"
#include "CGameObject.h"
#include "EC/GameObjectProxy.h"
#include "CGameObjectArray.h"
#include "WorldDatabase.h"
namespace Gff4 { class Template; }

// Game object type ids the exe compares against from memory (0x00B593FA..0x00B5940C,
// immediately preceding L"CGameObject" at 0x00B59410 in GOG .rdata).
extern const unsigned char DAT_00B593FA = 3;
extern const unsigned char DAT_00B593FB = 4;
extern const unsigned char DAT_00B593FC = 6;
extern const unsigned char DAT_00B593FD = 7;
extern const unsigned char DAT_00B593FE = 8;
extern const unsigned char DAT_00B593FF = 9;
extern const unsigned char DAT_00B59400 = 0xA;
extern const unsigned char DAT_00B59401 = 0xC;
extern const unsigned char DAT_00B59402 = 0xD;
extern const unsigned char DAT_00B59403 = 5;
extern const unsigned char DAT_00B59404 = 0xF;
extern const unsigned char DAT_00B59405 = 0x10;
extern const unsigned char DAT_00B59406 = 0x11;
extern const unsigned char DAT_00B59407 = 0x12;
extern const unsigned char DAT_00B59408 = 0x13;
extern const bool DAT_00B59409 = false;
extern const int DAT_00B5940C = -1;

// From src/Game/0x00A57F70_CGameObject_GetDebugString.cpp
// FUNCTION: 0x00A57F70
void CGameObject::GetDebugString(ECBase::ECString *outString)
{
    if (AsModule())
    {
        outString->Assign(L"CModule");
        return;
    }
    if (AsArea())
    {
        outString->Assign(L"CArea");
        return;
    }
    if (GetCreature())
    {
        outString->Assign(L"CCreature");
        return;
    }
    if (AsItem())
    {
        outString->Assign(L"CItem");
        return;
    }
    if (AsTrigger())
    {
        outString->Assign(L"CTrigger");
        return;
    }
    if (AsWayPoint())
    {
        outString->Assign(L"CWaypoint");
        return;
    }
    if (AsProjectile())
    {
        outString->Assign(L"CProjectile");
        return;
    }
    if (AsPlaceable())
    {
        outString->Assign(L"CPlaceable");
        return;
    }
    if (AsAreaOfEffectObject())
    {
        outString->Assign(L"CAreaOfEffectObject");
        return;
    }
    if (AsVisualEffect())
    {
        outString->Assign(L"CCVisualEffect");
        return;
    }
    if (AsObject())
    {
        outString->Assign(L"CCObject");
        return;
    }
    outString->Assign(L"CGameObject");
}

// From src/Game/0x00A580E0_CGameObjectArray_AddObject.cpp
// FUNCTION: 0x00A580E0
unsigned int CGameObjectArray::AddObject(unsigned int id, GameObject *obj)
{
    if (obj == 0)
    {
        return 0xffffffff;
    }
    unsigned int r = WorldDatabase::Get()->AddObject(id, obj);
    reinterpret_cast<CGameObject *>(obj)->SetId(r);
    return r;
}

// FUNCTION: 0x00A58120
bool CGameObjectArray::RemoveObject(unsigned int id, unsigned int *out)
{
    *out = 0;
    CGameObject *obj = static_cast<CGameObject *>(WorldDatabase::Get()->FindObject(id, true));
    if (obj != 0)
    {
        SmartData::Attribute<int> *attr = reinterpret_cast<SmartData::Attribute<int> *>(obj->AsModule());
        if (attr != 0)
        {
            *out = attr->Get();
            reinterpret_cast<EC::GameObjectProxy *>(attr)->SetObject(0);
        }
        WorldDatabase::Get()->ReleaseObjectPtr(reinterpret_cast<unsigned int *>(&obj));
    }
    WorldDatabase::Get()->ReleaseObjectById(id);
    return false;
}

// FUNCTION: 0x00A58190
bool CGameObjectArray::GetGameObject(unsigned int id, CGameObject **out)
{
    *out = 0;
    CGameObject *obj = static_cast<CGameObject *>(WorldDatabase::Get()->FindObject(id, true));
    if (obj != 0)
    {
        SmartData::Attribute<CGameObject *> *attr = reinterpret_cast<SmartData::Attribute<CGameObject *> *>(obj->AsModule());
        if (attr != 0)
        {
            *out = attr->Get();
        }
        WorldDatabase::Get()->ReleaseObjectPtr(reinterpret_cast<unsigned int *>(&obj));
    }
    bool ok = (*out == 0);
    return ok;
}

// From src/Game/0x00A581F0_CGameObject_IsOfTypeMask.cpp
// FUNCTION: 0x00A581F0
bool CGameObject::IsOfTypeMask(unsigned int mask)
{
    return ((1u << (typeId - 1)) & mask) != 0;
}

// From src/Game/0x00A58210_CGameObjectArray_RemoveObject.cpp
// FUNCTION: 0x00A58210
bool CGameObjectArray::RemoveObject(unsigned int id)
{
    return RemoveObject(id, &id);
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
void CGameObject::SaveToStruct(Gff4::BlockRef *saveBlock)
{
    int value = CGameObject_data.Get();
    saveBlock->SetInt32(0x17, &value);
}

// From src/Game/0x00A582E0_CGameObject_DefineObjectIdField.cpp
// FUNCTION: 0x00A582E0
void CGameObject::DefineObjectIdField(Gff4::Template *saveTemplate, Gff4::RootedFile *registry)
{
    (void)registry;
    Gff4::Template *schema = saveTemplate;
    schema->AddField(0x17, Gff4::FieldType(5));
}

// Slot 7: not a module (0x004137B0, the shared "return 0").
CCModule *CGameObject::AsModule()
{
    return 0;
}
