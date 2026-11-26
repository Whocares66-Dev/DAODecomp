#include "CCItem.h"
#include "SmartData/Attribute.h"
#include "CItem.h"
#include "CGameObject.h"
#include "AnimBase.h"
#include "ItemMove.h"
#include "CRules.h" // verified class header (tools/adopt.py)
#include <windows.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <AttachRuneToItemMessage.h>
#include <CCItem.h>
#include <ItemMove.h>
#include <CClientExoApp.h>
#include "MessageRegistry.h"
#include "RepairItemMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)

inline Messages::Private::MessageHandler::MessageHandler() { }

extern CRules* g_rules;
extern "C" void __cdecl _invalid_parameter_noinfo();

class SmartAttributeInt
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void GetOwner();
    virtual void Set(int value);
};

extern CClientExoApp* g_clientExoApp;

static __forceinline void GetWearer(unsigned int id, CCCreature*& out)
{
    out = g_clientExoApp->GetCreatureById(id);
}

// From src/Game/0x006A4440_CCItem_IsDroppableByte.cpp

// FUNCTION: 0x006A4440
unsigned char CCItem::IsDroppableByte(CCItem* item)
{
    return item->droppable;
}

// From src/Game/0x00752B10_CCItem_SetBaseItem.cpp
// FUNCTION: 0x00752B10
void CCItem::SetBaseItem(unsigned short baseItem)
{
    CItem::SetBaseItem(baseItem);
    this->vf64();
}

// From src/Game/0x00752B80_CCItem_ReleaseAnimation.cpp
// FUNCTION: 0x00752B80
void CCItem::ReleaseAnimation()
{
    AnimBase* anim = (AnimBase*)GetAnimation();
    if (anim != 0) {
        anim->Unload();
    }
}

// From src/Game/0x00752C70_CCItem_GetBaseItemType.cpp
// FUNCTION: 0x00752C70
int CCItem::GetBaseItemType()
{
    return baseItemType;
}

// From src/Game/0x00752C80_CCItem_GetShowMaterial.cpp
// FUNCTION: 0x00752C80
bool CCItem::GetShowMaterial()
{
    return showMaterial != 0;
}

// From src/Game/0x00752C90_CCItem_ForScript_DestroyObject.cpp
// FUNCTION: 0x00752C90
void CCItem::ForScript_DestroyObject(int param_1)
{
    if (param_1 == 0) {
        ItemLocation::RemoveItemFromItsLocation(this, -1);
    }
    CCObject::ForScript_DestroyObject(param_1);
}

// From src/Game/0x00752D60_CCItem_IsCurrentVfxProperty.cpp
// FUNCTION: 0x00752D60
bool CCItem::IsCurrentVfxProperty(int propertyId)
{
    return propertyId == currentVfxPropertyId;
}

// From src/Game/0x00752E20_CCItem_SetDescription.cpp
// FUNCTION: 0x00752E20
void CCItem::SetDescription(TlkString description)
{
    this->description.Set(description);
}

// From src/Game/0x00753070_CCItem_GetMaxStackSize.cpp
// FUNCTION: 0x00753070
int CCItem::GetMaxStackSize()
{
    int local = 0;
    g_rules->GetInt(6, baseItemRow, 0x39974122, &local);
    return local;
}

// From src/Game/0x007530A0_CCItem_GetStatColumnHash.cpp
// FUNCTION: 0x007530A0
unsigned int CCItem::GetStatColumnHash(int statId)
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x6d);
    unsigned int result = 0;
    if (table != 0) {
        ECBase::ECString s;
        table->GetStringByRowId(statId, 0xb49ca166, &s);
        result = ((ECBase::ECString*)&s)->ToLowerAscii().Crc32();
    }
    return result;
}

// From src/Game/0x00753170_CCItem_GetSoundVariation.cpp
// FUNCTION: 0x00753170
int CCItem::GetSoundVariation()
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(6);
    if (table != 0) {
        table->GetIntByRowId(baseItemRow, 0xec2488dc, &result);
    }
    return result;
}

// From src/Game/0x007532A0_CCItem_GetPiercingType.cpp
// FUNCTION: 0x007532A0
int CCItem::GetPiercingType()
{
    int result = 0;
    if (g_rules != 0) {
        g_rules->GetInt(6, baseItemRow, 0x97f088c1, &result);
    }
    return result;
}

// From src/Game/0x007532D0_CCItem_GetRuneSlotMask.cpp
// FUNCTION: 0x007532D0
unsigned int CCItem::GetRuneSlotMask()
{
    return runeSlotMask.Get();
}

// From src/Game/0x007536C0_CCItem_SetPropertyVfxId.cpp
// FUNCTION: 0x007536C0
void CCItem::SetPropertyVfxId(unsigned index, int vfxId)
{
    propertyVfxIds[index] = vfxId;
}

// From src/Game/0x007582C0_CCItem_CloneObject.cpp
// FUNCTION: 0x007582C0
CCItem* CCItem::Clone()
{
    // The covariant override's body sits in slot 5 of the table at +0x18 and receives that subobject's pointer.
    return new CCItem(*this);
}

// From src/Game/0x00752BD0_CCItem_SetUnique.cpp
// FUNCTION: 0x00752BD0
void CCItem::SetUnique(int unique)
{
    this->unique.Set(unique);
}

// From src/Game/0x00759B00_CCItem_HandleMessage_AttachRuneToItemMessage.cpp
// FUNCTION: 0x00759B00
bool CCItem::HandleMessage_AttachRuneToItemMessage(AttachRuneToItemMessage* msg)
{
    unsigned int slot = msg->slotIndex;
    bool success = false;
    ECBase::ECDynArray<unsigned int>* slots = runeSlots.GetValueAddress();
    CCCreature* creature;
    GetWearer(wearerId, creature);
    if (slot < slots->size() && *&(*slots)[slot] == ~0u) {
        CCItem* item = g_clientExoApp->GetItemById(msg->runeItemId);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success == 1) {
            CCCreature* c = creature;
            if (c != 0) {
                RemoveCreatedEffects(reinterpret_cast<CCObject*>(c), 0xffffffff);
            }
            *static_cast<unsigned int*>(slots->At(msg->slotIndex)) = msg->runeItemId;
            if (c != 0) {
                ApplyProperties(reinterpret_cast<CCObject*>(c), this);
            }
            RecalculateCost();
            success = true;
        }
    }
    runeSlots.NotifyObservers();
    vf64();
    return success;
}

// From src/Game/0x00753FA0_CCItem_RegisterHandler_RepairItemMessage.cpp
namespace Registration
{
class CCItem : public ::CCItem
{
public:
    static void* StaticClassInfo();
    bool HandleMessage_RepairItemMessage(const RepairItemMessage& msg);
    void RegisterHandler_RepairItemMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, RepairItemMessage, &CCItem::HandleMessage> Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCItem::*Callback)(const RepairItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCItem::HandleMessage_RepairItemMessage;
}

// FUNCTION: 0x00753FA0
void Registration::CCItem::RegisterHandler_RepairItemMessage()
{
    Handler* h = new Handler();
    if ((RepairItemMessage::GetType::s_guard & 1) == 0) {
        RepairItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RepairItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&RepairItemMessage::s_classInfo, (unsigned int)h);
}

// From src/Game/0x00759F50_CCItem_RegisterMessageHandlers.cpp
// FUNCTION: 0x00759F50
void CCItem::RegisterMessageHandlers()
{
    CCItem* self = (CCItem*)MessageRegistry::Get();
    self->RegisterHandler_RepairItemMessage();
    self = (CCItem*)MessageRegistry::Get();
    self->RegisterHandler_AttachRuneToItemMessage();
    self = (CCItem*)MessageRegistry::Get();
    self->RegisterHandler_DetachRuneFromItemMessage();
}
