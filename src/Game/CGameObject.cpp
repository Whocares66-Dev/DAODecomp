// The original translation unit of the object 0x00A58230..0x00A583F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "ECBase/ECString.h"
#include "Gff4/Template.h"
#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include <new>

__forceinline RimLoadedMessage::NameStorage::NameStorage()
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString();
}

__forceinline RimLoadedMessage::NameStorage::NameStorage(const NameStorage &other)
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(
        *reinterpret_cast<const ECBase::ECString *>(other.storage));
}

__forceinline RimLoadedMessage::NameStorage::NameStorage(const ECBase::ECString &name)
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(name);
}

__forceinline RimLoadedMessage::NameStorage::~NameStorage()
{
    reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
}

__forceinline RimLoadedMessage::NameStorage &RimLoadedMessage::NameStorage::operator=(const NameStorage &other)
{
    *reinterpret_cast<ECBase::ECString *>(storage) = *reinterpret_cast<const ECBase::ECString *>(other.storage);
    return *this;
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

// From src/Game/0x00A582E0_CGameObject_DefineObjectIdField.cpp
// FUNCTION: 0x00A582E0
void CGameObject::DefineObjectIdField(void *saveTemplate, void *registry)
{
    (void)registry;
    Gff4::Template *schema = static_cast<Gff4::Template *>(saveTemplate);
    schema->AddField(0x17, Gff4::FieldType(5));
}

// Slot 7: not a module (0x004137B0, the shared "return 0").
int CGameObject::AsModule()
{
    return 0;
}

// From src/Messaging/0x00A58330_RimLoadedMessage_RimLoadedMessage_FromName.cpp
// FUNCTION: 0x00A58330
RimLoadedMessage::RimLoadedMessage(const ECBase::ECString &name) : Messages::GameMessage(), rimName(name)
{
}
