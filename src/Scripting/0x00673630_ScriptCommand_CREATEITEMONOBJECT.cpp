#include <windows.h>
#include <CCItem.h>
#include <ItemPossessor.h>
#include "ItemMove.h"

// the exe calls the new items' back out of line (one folded body for pointer elements)
template<> CCItem*& ECBase::ECDynArray<CCItem*>::Back();

class CVirtualMachine {
public:
    int StackPopResource(ECBase::ECString* out);
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
    int StackPopString(ECBase::ECString* out);
    int StackPushObject(int value);
};

class CResRef {
public:
    int data[17];
    CResRef(ECBase::ECString* wstring);
};

class CClientExoApp {
public:
    ItemPossessor* GetItemPossessorById(unsigned int id);
    CCObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
extern int DAT_00B5940C;
struct InventoryFlagsGuard {
    unsigned int saved;
    __forceinline InventoryFlagsGuard(unsigned int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
    __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};

class ScriptCommand {
public:
    int CREATEITEMONOBJECT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00673630
int ScriptCommand::CREATEITEMONOBJECT(int, int argc)
{
    int args[4];
    int result;
    ECBase::ECString resName;
    if (g_pVirtualMachine->StackPopResource(&resName) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject((unsigned int*)&args[2]) == 0)
        return -639;
    args[0] = 1;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    args[1] = 0;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    args[3] = 1;
    if (argc >= 6 && g_pVirtualMachine->StackPopInteger(&args[3]) == 0)
        return -639;
    result = DAT_00B5940C;
    if (mode == 1 && args[0] > 0) {
        ItemPossessor* p = g_clientExoApp->GetItemPossessorById(args[2]);
        if (p != 0) {
            ECBase::ECDynArray<CCItem*> bc(0);
            bool created;
            { CResRef item(&resName); created = CCItem::CreateItemsFromTemplate(&item, &tag, args[0], &bc); }
            if (created) {
                for (unsigned int i = 0; i < bc.size(); ++i) {
                    bool interactive = args[3] != 0;
                    CCItem** e = static_cast<CCItem**>(bc.At(i));
                    (*e)->droppable = interactive;
                }
                unsigned int bits = 0x10;
                if (args[1] != 0) bits = 0x14;
                InventoryFlagsGuard flags(bits);
                p->MoveItemListIn(&bc);
                CCItem* last = bc.Back();
                result = last->CGameObject_data.Get();
                CCObject* obj = g_clientExoApp->GetObjectById(args[2]);
                if (obj != 0 && obj->vf24() != 0)
                    obj->SetObjectInteractive(1);
            }

        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    return 0;
}
