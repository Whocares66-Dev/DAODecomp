// The original translation unit of the object 0x00A57F70..0x00A58300 (tools/tu_map.py), functions in exe order.

#include "PCH/CorePCH.h"
#include "CGameObject.h"
#include "Gff4/FieldTypeCode.h"
#include "Gff4/FieldIds.h"
#include "EC/GameObjectProxy.h"
#include "CGameObjectArray.h"
#include "WorldDatabase.h"

// Game object type ids the exe compares against from memory (0x00B593FA..0x00B5940C,
// immediately preceding L"CGameObject" at 0x00B59410 in GOG .rdata).
extern const unsigned char kObjectTypeModule = 3;
extern const unsigned char kObjectTypeArea = 4;
extern const unsigned char kObjectTypeCreature = 6;
extern const unsigned char kObjectTypeItem = 7;
extern const unsigned char kObjectTypeTrigger = 8;
extern const unsigned char kObjectTypeProjectile = 9;
extern const unsigned char kObjectTypePlaceable = 0xA;
extern const unsigned char kObjectTypeAreaOfEffectObject = 0xC;
extern const unsigned char kObjectTypeWaypoint = 0xD;
extern const unsigned char kObjectTypeStore = 5;
extern const unsigned char kObjectTypeSound = 0xF;
extern const unsigned char kObjectTypeParty = 0x10;
extern const unsigned char kObjectTypeMapPatch = 0x11;
extern const unsigned char kObjectTypeVisualEffect = 0x12;
extern const unsigned char kObjectTypeMap = 0x13;
// CGameObjectArray::GetGameObject's result when the id finds an object.
extern const bool kGameObjectArraySuccess = false;
extern const int kInvalidObjectId = -1;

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

// FUNCTION: 0x00A580E0
unsigned int CGameObjectArray::AddObject(unsigned int id, CGameObject *obj)
{
    if (obj == 0)
    {
        return 0xffffffff;
    }
    unsigned int r = WorldDatabase::Get()->AddObject(id, obj);
    obj->SetId(r);
    return r;
}

// FUNCTION: 0x00A58120
bool CGameObjectArray::RemoveObject(unsigned int id, CGameObject **out)
{
    *out = 0;
    EC::WDObject *obj = WorldDatabase::Get()->FindObject(id, true);
    if (obj != 0)
    {
        EC::GameObjectProxy *proxy = obj->AsGameObjectProxy();
        if (proxy != 0)
        {
            *out = proxy->GetObject();
            proxy->SetObject(0);
        }
        WorldDatabase::Get()->ReleaseObjectPtr(&obj);
    }
    WorldDatabase::Get()->ReleaseObjectById(id);
    return false;
}

// FUNCTION: 0x00A58190
bool CGameObjectArray::GetGameObject(unsigned int id, CGameObject **out)
{
    *out = 0;
    EC::WDObject *obj = WorldDatabase::Get()->FindObject(id, true);
    if (obj != 0)
    {
        EC::GameObjectProxy *proxy = obj->AsGameObjectProxy();
        if (proxy != 0)
        {
            *out = proxy->GetObject();
        }
        WorldDatabase::Get()->ReleaseObjectPtr(&obj);
    }
    bool notFound = (*out == 0);
    return notFound;
}

// FUNCTION: 0x00A581F0
bool CGameObject::IsOfTypeMask(unsigned int mask)
{
    return ((1u << (objectType - 1)) & mask) != 0;
}

// FUNCTION: 0x00A58210
bool CGameObjectArray::RemoveObject(unsigned int id)
{
    CGameObject *object;
    return RemoveObject(id, &object);
}

// FUNCTION: 0x00A58230
CGameObject::~CGameObject()
{
}

// FUNCTION: 0x00A58240
CGameObject::CGameObject(unsigned char objectType, unsigned int objectId) : CGameObject_data(0u)
{
    CGameObject_data.Set(objectId);
    this->objectType = objectType;
}

// FUNCTION: 0x00A582C0
void CGameObject::SaveToStruct(Gff4::BlockRef *saveBlock)
{
    int value = CGameObject_data.Get();
    saveBlock->SetInt32(Gff4::FieldId::ObjectID, value);
}

// FUNCTION: 0x00A582E0
void CGameObject::DefineObjectIdField(Gff4::Template *saveTemplate, Gff4::RootedFile *registry)
{
    (void)registry;
    Gff4::Template *schema = saveTemplate;
    schema->AddField(Gff4::FieldId::ObjectID, Gff4::FieldType(Gff4::kFieldTypeSint32));
}

// Slot 7: not a module (0x004137B0, the shared "return 0").
CCModule *CGameObject::AsModule()
{
    return 0;
}
