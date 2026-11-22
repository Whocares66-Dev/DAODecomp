#include "GASFnCall.h"  // verified class header (tools/adopt.py)
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct Item { int unk0, unk4; ItemOps* unk8; };
struct Context { Item** FUN_009AE9F0(Item**); };


struct GASSelectionCtorFunction { static void getFocus(GASFnCall*); };
struct Ref { int pad[3]; int count; };
struct GASString { int pad[3]; Ref* ref; };
Context* __fastcall FUN_00930D10(char*);

GASString* __fastcall FUN_0097DC20(Item*);
void __fastcall FUN_00983360(GASValue*);
// FUNCTION: 0x009BE680
void GASSelectionCtorFunction::getFocus(GASFnCall* args) {
    GASValue* result = (GASValue*)args->unk04;
    FUN_00983360(result);
    result->type = 1;
    if (args->unk18) {
        Item* __restrict item;
        FUN_00930D10((char*)args->unk18)->FUN_009AE9F0(&item);
        Item* focused = *(Item* volatile*)&item;
        if (focused) {
            GASString* str = FUN_0097DC20(focused);
            result = (GASValue*)args->unk04;
            if (result->type >= 5) FUN_00983360(result);
            result->type = 5;
            Ref* ref = str->ref;
            *(Ref**)(result->pad + 3) = ref;
            ++ref->count;
            focused->unk8->second(focused, 0);
        }
    }
}




