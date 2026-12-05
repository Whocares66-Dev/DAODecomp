// The original translation unit of the object 0x00A57F70..0x00A583F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "EC/GameObjectProxy.h"
#include "CGameObjectArray.h"
#include "WorldDatabase.h"
#include "ECBase/ECString.h"
#include "Gff4/Template.h"
#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include <new>
#include "RIMTreeManager.h"
#include "Gff4/StructReader.h"
#include "ECResMan/ResMan.h"
#include <stddef.h>

namespace
{
typedef RIMTreeManager StdLayoutClass0;

typedef char StdOffset0_rootTree[offsetof(StdLayoutClass0, rootTree) == 0x8 ? 1 : -1];

typedef char StdOffset0_loadedTrees[offsetof(StdLayoutClass0, loadedTrees) == 0xC ? 1 : -1];

typedef char StdOffset0_loadingTrees[offsetof(StdLayoutClass0, loadingTrees) == 0x1C ? 1 : -1];

typedef char StdOffset0_queuedTrees[offsetof(StdLayoutClass0, queuedTrees) == 0x2C ? 1 : -1];

typedef char StdOffset0_unloadingTrees[offsetof(StdLayoutClass0, unloadingTrees) == 0x3C ? 1 : -1];

typedef char StdOffset0_unloadTimer[offsetof(StdLayoutClass0, unloadTimer) == 0x4C ? 1 : -1];

typedef char StdOffset0_childTrees[offsetof(StdLayoutClass0, childTrees) == 0x50 ? 1 : -1];

} // namespace

#include "RimUnloadedMessage.h"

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
bool CGameObjectArray::GetGameObject(unsigned int id, int *out)
{
    *out = 0;
    CGameObject *obj = static_cast<CGameObject *>(WorldDatabase::Get()->FindObject(id, true));
    if (obj != 0)
    {
        SmartData::Attribute<int> *attr = reinterpret_cast<SmartData::Attribute<int> *>(obj->AsModule());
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

// FUNCTION: 0x00A58300
ECBase::ECDynArray<ECBase::ECString> *RIMTree::GetAddress_0x48()
{
    return &rimNames;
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

// From
// src/Messaging/0x00A58390_RimUnloadedMessage_RimUnloadedMessage_FromName.cpp
// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(const ECBase::ECString &n) : name(n)
{
}
