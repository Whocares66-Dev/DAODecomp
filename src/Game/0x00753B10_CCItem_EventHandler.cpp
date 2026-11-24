// Candidate for 0x00753B10 CCItem::EventHandler.
#include <ItemMove.h>
#include <CCItem.h>
#include <CClientExoApp.h>

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00753B10
void CCItem::EventHandler(int type, int a, void* data, int b, int c)
{
    if (type == 0x10) {
        g_clientExoApp->GetCreatureById(ownerId);
        if (1 < stackSize.Get()) {
            SetStackSize(stackSize.Get() - 1);
        } else {
            ForScript_DestroyObject(0);
        }
    }
    else if (type != 0xb) {
    }
    else {
        if (destroyable != 0) {
            ItemPossessor* loc = g_clientExoApp->GetItemPossessorById(ownerId);
            if (loc != 0) {
                reinterpret_cast<ItemLocation*>(loc)->RemoveItemFromItsLocation_stdcall(this, -1);
            }
        }
    }
    ((CCObject*)this)->CCObject::EventHandler(type, a, data, b, c);
}
