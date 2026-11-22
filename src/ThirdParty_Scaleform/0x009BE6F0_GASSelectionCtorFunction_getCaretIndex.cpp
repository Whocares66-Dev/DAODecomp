#include "GASFnCall.h"  // verified class header (tools/adopt.py)
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ItemVTable { void* pad0[37]; int (__thiscall *type)(Item*); void* pad98[36]; int (__thiscall *caret)(Item*); };
struct Item { ItemVTable* vtable; int unk4; ItemOps* unk8; };
struct Context { Item** FUN_009AE9F0(Item**); };
struct GASSelectionCtorFunction { static void getCaretIndex(GASFnCall*); };
Context* __fastcall FUN_00930D10(char*);
void __fastcall FUN_00983360(GASValue*);
// FUNCTION: 0x009BE6F0
void GASSelectionCtorFunction::getCaretIndex(GASFnCall* args) {
    GASValue* result = (GASValue*)args->unk04;
    if (result->type >= 5) FUN_00983360(result);
    result->type = 3;
    *(double*)((char*)result + 4) = -1.0;
    if (args->unk18) {
        Item* item;
        FUN_00930D10((char*)args->unk18)->FUN_009AE9F0(&item);
        Item* focused = *(Item* volatile*)&item;
        if (focused) {
            if (focused->vtable->type(focused) == 4) {
                int index = focused->vtable->caret(focused);
                GASValue* __restrict numericResult = (GASValue*)args->unk04;
                *(volatile int*)&item = index;
                double value = (double)*(int*)&item;
                if (numericResult->type >= 5) FUN_00983360(numericResult);
                numericResult->type = 3;
                *(double*)((char*)numericResult + 4) = value;
            }
            focused->unk8->second(focused, 0);
        }
    }
}

