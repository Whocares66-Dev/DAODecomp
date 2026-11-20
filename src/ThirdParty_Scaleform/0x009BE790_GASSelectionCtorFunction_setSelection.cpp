#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ItemVTable { void* pad0[37]; int (__thiscall *type)(Item*); void* pad98[35]; void (__thiscall *selection)(Item*, int, int); };
struct Item { ItemVTable* vtable; int unk4; ItemOps* unk8; };
struct Context { Item** FUN_009AE9F0(Item**); };
struct GASValue { unsigned char type; char pad1[3]; double FUN_00983A20(char*); };
struct GASFnCall { int unk0; GASValue* result; char pad8[16]; char* unk18; GASValue* FUN_00983430(unsigned); };
struct GASSelectionCtorFunction { static void setSelection(GASFnCall*); };
Context* __fastcall FUN_00930D10(char*);
void __fastcall FUN_00983360(GASValue*);
typedef void (__thiscall *SelectionFn)(Item*, int, int);
__forceinline void applySelection(Item* p, GASFnCall* args, SelectionFn* slot) { (*slot)(p, (int)args->FUN_00983430(0)->FUN_00983A20(args->unk18), (int)args->FUN_00983430(1)->FUN_00983A20(args->unk18)); }
// FUNCTION: 0x009BE790
void GASSelectionCtorFunction::setSelection(GASFnCall* args) {
    GASValue* result = args->result;
    FUN_00983360(result);
    result->type = 0;
    if (args->unk18) {
        Item* item;
        FUN_00930D10(args->unk18)->FUN_009AE9F0(&item);
        Item* focused = item;
        if (focused) { _ReadWriteBarrier();
            if (focused->vtable->type(focused) == 4) {
                applySelection(focused, args, &focused->vtable->selection);
            }
            focused->unk8->second(focused, 0);
        }
    }
}

