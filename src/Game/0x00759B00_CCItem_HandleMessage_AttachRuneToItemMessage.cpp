#include <AttachRuneToItemMessage.h>
#include <CCItem.h>
#include <ItemMove.h>
#include <CClientExoApp.h>

extern CClientExoApp* g_clientExoApp;

static __forceinline void GetWearer(unsigned int id, CCCreature*& out) { out = g_clientExoApp->GetCreatureById(id); }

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
