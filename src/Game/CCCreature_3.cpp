#include "CCCreature.h"
#include "ECBase/ECString.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "GraphicsStructures/ObjectNode.h"
#include "C2DASource.h"
#include "CRules.h"
#include "SmartData/Attribute.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "Stub.h"
#include "SwitchWeaponSetMessage.h"
#include "Math/Vector4f.h"
#include "CCArea.h"
#include "MovementPath.h"
#include "Physics/PhysicsControllerCapsule.h"  // verified class header (tools/adopt.py)
#include "Money.h"
#include "CResRef.h"
#include "CCPlaceable.h"
#include <windows.h>
#include "ItemIteratorHandle.h"  // first: its iterator interface still names the key type ItemLocation
#include "ItemIteratorImpl.h"
#include "Inventory.h"
#include "Equipment.h"
#include "ItemPossessor.h"

class CCCreature;

namespace GUI {
class GUIFloatyLayer {
public:
    unsigned int AddFloaty(::CCCreature* owner, int kind);
};
}

namespace FloatyLayer {
GUI::GUIFloatyLayer* Get();
}

#define __forceinline __declspec(noinline) inline
#define throw(...)
#undef throw
#undef __forceinline

class Creature;
extern const wchar_t DAT_00adee0c[];


namespace Audio {
unsigned char __cdecl ShouldPlayMovementSound(Creature* creature);
}



#pragma inline_depth(0)

class LookAt {
public:
    void ResetToNeutral();
};

class CCreaturePlaceable {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54();
    virtual void vf55(); virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64();
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68(); virtual void vf69();
    virtual void vf70(); virtual void vf71(); virtual void vf72(); virtual void vf73(); virtual void vf74();
    virtual void vf75(); virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84();
    virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88(); virtual void vf89();
    virtual void vf90(); virtual void vf91(); virtual void vf92(); virtual void vf93(); virtual void vf94();
    virtual void vf95(); virtual void vf96(); virtual void vf97(); virtual void vf98(); virtual void vf99();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106();
    virtual void SetHighlighted(bool value);  // slot 107
    int pad0[(0x600 - 4) / 4];
    int unk600;
};

class CClientExoApp {
public:
    CCreaturePlaceable* GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// The node name is the caller's temporary, built before the lookup's receiver.
static __forceinline GraphicsStructures::ObjectNode* FindNodeNamed(Graphics::IAnimatable* animatable, const ECBase::ECString& name)
{
    return animatable->FindNodeByName(&name);
}

class CCCombatData {
public:
    int combatState;
};

// CRules embeds an older, shorter table declaration.
#pragma inline_depth(0)

extern CRules* g_rules;

class AttrU {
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
    virtual void vf50();
    virtual void Set(unsigned int v);
    int pad[3];
};

class AttrB {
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
    virtual void vf50();
    virtual void Set(bool v);
    int pad[3];
};

__declspec(noinline) unsigned int CCCreature::GetSurfaceSoundRow()
{
    return surfaceSoundRow & 0xf;
}

// Complete the ItemLocation method declarations for this translation unit.
extern int g_inventoryFlags;

// the slot key in the order the exe builds it: the slot first, then the rest of the key
struct ItemSlot {
    int type, index;
    __forceinline ItemSlot(int t, int i) { type = t; index = i; }
};
struct SlotKey {
    int a, b;
    ItemSlot slot;
    int c, d;
    __forceinline SlotKey(const ItemSlot& s) : slot(s) { a = 0; b = 0; c = -1; d = -1; }
};

#define __forceinline __declspec(noinline) inline
#define throw(...)
#undef throw
#undef __forceinline


#pragma inline_depth(0)

// Keep the message destructor out of line, while retaining the original
// inlined construction. These code-generation controls do not change its layout.
#pragma optimize("", off)
#define SwitchWeaponSetMessage(...) __forceinline SwitchWeaponSetMessage(__VA_ARGS__)
#undef SwitchWeaponSetMessage
#pragma optimize("", on)
#pragma inline_depth(2)

typedef Math::Vector4f Vec4;
struct __declspec(align(16)) AlignedVector {
    float x, y, z, w;
};

__declspec(noinline) MovementPath* CCCreature::Movement() { return *(MovementPath**)((char*)this + 0xa40); }

__forceinline bool IteratorValid(const ItemIteratorHandle& it) { return it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false; }
__forceinline CCItem* IteratorCurrent(const ItemIteratorHandle& it) { return it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0; }
__forceinline void IteratorNext(const ItemIteratorHandle& it) { if (it.handle) ((ItemIteratorImpl*)it.handle)->Next(); }



extern int g_emptyString;

// From src/Game/0x0069E490_CCCreature_CreateOffscreenIndicatorFloaty.cpp
// FUNCTION: 0x0069E490
void CCCreature::CreateOffscreenIndicatorFloaty()
{
    if (offscreenIndicatorFloaty == 0)
    {
        offscreenIndicatorFloaty = FloatyLayer::Get()->AddFloaty(this, 5);
    }
}

// From src/Game/0x0069E7F0_CCCreature_BuildMovementSoundKey.cpp
// FUNCTION: 0x0069E7F0
bool CCCreature::BuildMovementSoundKey(void* event, void* key)
{
    if (Audio::ShouldPlayMovementSound((Creature*)this))
    {
        const wchar_t* name = *(const wchar_t**)((char*)event + 0x1c);
        unsigned int crc = ((ECBase::ECString*)&((ECBase::ECString*)&((ECBase::ECString*)&ECBase::ECString(name))->Trim(DAT_00adee0c))->ToLowerAscii())->Crc32();
        ((int*)key)[0] = 2;
        ((int*)key)[2] = unk930;
        ((int*)key)[1] = crc;
        return true;
    }
    return false;
}

// From src/Game/0x0069EA50_CCCreature_SetLookAtEnabled.cpp
// FUNCTION: 0x0069EA50
void CCCreature::SetLookAtEnabled(bool enabled)
{
    if (lookAtEnabled)
    {
        if (!enabled)
        {
            if (GetLookAt() != 0)
            {
                LookAt* l = (LookAt*)GetLookAt();
                l->ResetToNeutral();
            }
        }
        lookAtEnabled = enabled;
        return;
    }
    lookAtEnabled = enabled;
}

// From src/Game/0x0069FFB0_CCCreature_SetHighlighted.cpp
// FUNCTION: 0x0069FFB0
void CCCreature::SetHighlighted(bool value)
{
    CCObject::SetHighlighted(value);
    CCreaturePlaceable* p = g_clientExoApp->GetPlaceableById(bodyBagId);
    if (p != 0 && p->unk600 != 0)
    {
        p->SetHighlighted(value);
    }
}

// From src/Game/0x006A1EF0_CCCreature_HeadTransform.cpp
// FUNCTION: 0x006A1EF0
bool CCCreature::HeadTransform(float* out)
{
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject* model = anim->modelLods->currentModel;
        if (model != 0)
        {
            if (model->AsAnimatable() != 0)
            {
                GraphicsStructures::ObjectNode* child;
                {
                    child = FindNodeNamed(model->AsAnimatable(), L"head");
                }
                if (child != 0)
                {
                    child->EnsureTransformsUpdated();
                    child->GetWorldTranslation(out);
                    return true;
                }
            }
        }
    }
    return false;
}

// From src/Game/0x006A2580_CCCreature_IsInCombat.cpp
// FUNCTION: 0x006A2580
bool CCCreature::IsInCombat()
{
    return combatData->combatState == 1;
}

// From src/Game/0x006A3EB0_CCCreature_LoadEquipmentLayout.cpp
// FUNCTION: 0x006A3EB0
void CCCreature::LoadEquipmentLayout()
{
    CCCreature* self = this;
    C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0xa1));
    if (table)
    {
        struct { int flag; int count; int layout; } values;
        // Slot 0x14 returns the row count; the verified header still types vf14 as void.
        values.count = reinterpret_cast<int (__thiscall *)(C2DASource*)>((*reinterpret_cast<void***>(table))[5])(table);
        for (int row = 0; row < values.count; ++row)
        {
            std::wstring str;
            table->GetStringByRowIndex(row, 0x88578372, &str);
            if (tagText == reinterpret_cast<const ECBase::ECString&>(str) || row == 0)
            {
                table->GetIntByRowIndex(row, 0x35a753c0, &values.layout);
                table->GetIntByRowIndex(row, 0xaf79ba5c, &values.flag);
                equipmentLayout.Set(values.layout);
                canSwitchWeaponSets.Set(values.flag != 0);
                table->GetIntByRowIndex(row, 0xbf749e61, (int*)&equippableSlotMask);
            }
        }
    }
}

// From src/Game/0x006A5AD0_CCCreature_MakeBodyfallSoundKey.cpp
// FUNCTION: 0x006A5AD0
bool CCCreature::MakeBodyfallSoundKey(unsigned int *key)
{
    key[0] = 1;
    key[1] = field934;
    key[2] = GetSurfaceSoundRow();
    key[3] = unk930;
    return true;
}

// From src/Game/0x006A5CD0_CCCreature_DestroyMadeAmmo.cpp
// FUNCTION: 0x006A5CD0
void CCCreature::DestroyMadeAmmo(int weaponSet)
{
    if (g_inventoryFlags & 0x200)
        return;
    SlotKey key(ItemSlot(2, weaponSet));
    CCItem* item = reinterpret_cast<ItemLocation*>(equipment.Get())->GetItemAt(reinterpret_cast<const ItemLocationKey&>(key));
    if (item != 0 && reinterpret_cast<Stub*>(reinterpret_cast<char*>(item) + 0x5d0)->GetByte_0xC() != 0)
    {
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, 1);
        if (move.success == 1)
        {
            move.item->ForScript_DestroyObject(0);
        }
    }
}

// From src/Game/0x006A6230_CCCreature_OnAnimEventAttackImpact.cpp
// FUNCTION: 0x006A6230
void CCCreature::OnAnimEventAttackImpact(void* event)
{
    bool useMain = true;
    if (event != 0)
    {
        ECBase::ECString s(*(const wchar_t**)((char*)event + 0x1c));
        if (((ECBase::ECString*)&s)->Find(L"Left", 0) != -1)
            useMain = false;
    }
    void* impact;
    if (useMain)
        impact = GetMainHandAttackRecord();
    else
        impact = GetOffHandAttackRecord();
    RaiseAttackImpact(event, impact);
}

// From src/Game/0x006AB3C0_CCCreature_HandleMessage_SwitchWeaponSetNowMessage.cpp
// FUNCTION: 0x006AB3C0
bool CCCreature::HandleMessage_SwitchWeaponSetNowMessage(int unused)
{
    SwitchWeaponSetMessage msg;
    return HandleMessage_SwitchWeaponSetMessage(&msg);
}

// From src/Game/0x006B1790_CCCreature_SnapToGround.cpp
// FUNCTION: 0x006B1790
void CCCreature::SnapToGround(bool skipOverlapTest)
{
    if (physicsController == 0) return;
    Vec4 p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    RefreshGroundCache();
    p.z = groundHeight;
    if (skipOverlapTest || ControllerOverlaps(&p)) {
        CCArea* area = GetArea();
        if (area != 0) {
            Vec4 q;
            q.x = p.x;
            q.y = p.y;
            q.z = p.z;
            Movement()->parameters->moverId = CGameObject_data.Get();
            int ok;
            if (movementController.IsMoving() == true) {
                AlignedVector tmp;
                Vector3* n = Vector3::Normalized((Vector3*)&tmp, (const Vector3*)&movementController.movementDirection);
                Vec4 d; float y,z;
                y = n->y * -1.0;
                z = n->z * -1.0;
                d.x = n->x * -1.0;
                d.y = y; d.z = z;
                ok = area->NearestFree(&q, &d, 1.0f, Movement(), 0, &p) != 0;
            } else {
                ok = area->GetSafeLocation(&q, 10.0f, Movement(), 0, &p, true, 0, 0.0f);
            }
            if (ok != 0) {
                snappingToGround = true;
                SetPosition(&p, false);
                Physics::PhysicsControllerCapsule* ctrl = physicsController;
                snappingToGround = false;
                if (controllerRadius == -1.0f) {
                    controllerRadius = ctrl->GetRadius();
                    ctrl->SetRadius(0.01f);
                }
                if (controllerHeight == -1.0f) {
                    controllerHeight = ctrl->GetHeight();
                    ctrl->SetHeight(0.01f);
                }
            }
        }
    }
    p.z = controllerCenterY + p.z;
    physicsController->SetPosition(&p.x);
}

// From src/Game/0x006B9620_CCCreature_MoveLootToBag.cpp
// FUNCTION: 0x006B9620
void CCCreature::MoveLootToBag(CCPlaceable* bag)
{
    SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup>* equipmentAttribute = &equipment;
    unsigned int weaponSet = 0;
    unsigned int count = (unsigned int)equipmentAttribute->Get()->GetSetCount();
    if (count > 0)
    {
        do
        {
            DestroyMadeAmmo(weaponSet);
            weaponSet = weaponSet + 1;
            count = (unsigned int)equipmentAttribute->Get()->GetSetCount();
        } while (weaponSet < count);
    }

    SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup>* inventoryAttribute = &inventory;
    {
        ItemIteratorHandle it1((ItemContainer*)inventoryAttribute->Get());
        while (IteratorValid(it1)) {
            if (IteratorCurrent(it1) && IteratorCurrent(it1)->droppable) {
                CCItem* item = IteratorCurrent(it1);
                ItemLocation* dest = bag->inventory.Get();
                ItemLocation::MoveItemFindingPlace(item, dest);
            }
            IteratorNext(it1);
        }
    }
    {
        // Preserve separate storage for the equipment iterator.
        struct { int : 32; ItemIteratorHandle iterator; } scope = {(ItemContainer*)equipment.Get()};
        ItemIteratorHandle& it2 = scope.iterator;
        while (IteratorValid(it2)) {
            if (IteratorCurrent(it2) && IteratorCurrent(it2)->droppable) {
                CCItem* item = IteratorCurrent(it2);
                ItemLocation* dest = bag->inventory.Get();
                ItemLocation::MoveItemFindingPlace(item, dest);
            }
            IteratorNext(it2);
        }
    }

    ECBase::ECDynArray<CCItem*> vec(0);
    int total = inventoryAttribute->Get()->money.Get()->total.Get();
    if (total > 0)
    {
        bool made;
        { CResRef r;
        r.FromWideCString((unsigned short*)L"gen_im_copper.uti");
        made = CCItem::CreateItemsFromTemplate(&r, &g_emptyString, total, &vec); }
        if (made)
        {
            bag->MoveItemListIn(&vec);
            inventoryAttribute->Get()->money.Get()->Subtract(total);
        }
    }
}
