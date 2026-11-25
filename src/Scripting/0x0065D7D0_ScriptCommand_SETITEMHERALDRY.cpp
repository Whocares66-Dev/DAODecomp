#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CAppearance.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace Items {
unsigned int MaskToSlot(unsigned int mask);  // 0x00A66490
}

// FUNCTION: 0x0065D7D0
int ScriptCommand::SETITEMHERALDRY(int, int)
{
    int value;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    item->heraldry = (unsigned char)value;
    unsigned int cid = item->ownerId;
    CClientExoApp* app = g_clientExoApp;
    _ReadWriteBarrier();
    CCCreature* creature = app->GetCreatureById(cid);
    if (creature == 0 || creature->appearance == 0)
        return 0;
    unsigned int slot = CAppearance::SlotOfInventorySlot(Items::MaskToSlot(item->GetEquippableSlots()));
    creature->appearance->SetSlotHeraldry((unsigned char)slot, value);
    creature->SetAppearance(creature->appearance, 0, 1, 0);
    return 0;
}
