#include <intrin.h>
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ItemVTable { void* pad[45]; bool (__thiscall *isFocusable)(Item*); };
struct Item { ItemVTable* vtable; int unk4; ItemOps* unk8; };
struct RefObj { int pad[3]; int count; void FUN_009802B0(); };
struct Context { void FUN_009535A0(Item*); };
struct GASEnvironment2 { bool FUN_0093D340(void*, int, int); };
struct GASSelectionCtorFunction { static void setFocus(GASFnCall*); };
struct TextRef { int* text; GASValue* value; int a,b,c,d; };
Context* __fastcall FUN_00930D10(GASEnvironment2*);
GASValue* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);
void __fastcall FUN_00983360(GASValue*);
int* __fastcall FUN_00983980(GASValue*, void*, RefObj**, GASEnvironment2*, int);
Item* __fastcall FUN_00982CA0(GASValue*, void*, GASEnvironment2*);
struct ValueStorage { int words[4]; };
__declspec(nothrow) __forceinline void ApplyFocus(GASFnCall* args, Item* item) { GASValue* result;
        if (item) {
            if (item->vtable->isFocusable(item)) {
                FUN_00930D10(((GASEnvironment2*)args->unk18))->FUN_009535A0(item);
                result = ((GASValue*)args->unk04);
                FUN_00983360(result);
                result->type = 2;
                *(unsigned char*)&result->pad[3] = 1;
            }

        } else {
            FUN_00930D10(((GASEnvironment2*)args->unk18))->FUN_009535A0(0);
            result = ((GASValue*)args->unk04);
            FUN_00983360(result);
            result->type = 2;
            *(unsigned char*)&result->pad[3] = 1;
        }
}
__declspec(nothrow) __forceinline Item* ResolveFocus(GASFnCall* args) { Item* item=0;
        if (((GASValue* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(args, 0)->type == 5) {
            RefObj* ref;
            ValueStorage storage; GASValue& value = *(GASValue*)&storage;
            value.type = 0;
            TextRef text;
            text.text = ((int* (__thiscall *)(GASValue*, RefObj**, GASEnvironment2*, int))FUN_00983980)(((GASValue* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(args, 0), &ref, ((GASEnvironment2*)args->unk18), -1);
            text.value = &value;
            text.a = 0; text.b = 0; text.c = 0; text.d = 0;
            bool found = ((GASEnvironment2*)args->unk18)->FUN_0093D340(&text, 0, 0);
            RefObj* tmp = ref; int* count = &tmp->count; --*count; _ReadWriteBarrier(); if (*count == 0) tmp->FUN_009802B0();
            if (found && value.type == 7) {
                item = ((Item* (__thiscall *)(GASValue*, GASEnvironment2*))FUN_00982CA0)(&value, ((GASEnvironment2*)args->unk18));
                if (item) item->unk8->first(item);
            }
            if (value.type >= 5) FUN_00983360(&value);
        } else {
            item = ((Item* (__thiscall *)(GASValue*, GASEnvironment2*))FUN_00982CA0)(((GASValue* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(args, 0), ((GASEnvironment2*)args->unk18));
            if (item) item->unk8->first(item);
        }
return item; }
template<class T> struct GPtr { T* p; GPtr() : p(0) {} ~GPtr() throw() { if (p) p->unk8->second(p,0); } };
// FUNCTION: 0x009BE500
void GASSelectionCtorFunction::setFocus(GASFnCall* args) {
    GASValue* result = ((GASValue*)args->unk04);
    FUN_00983360(result);
    result->type = 2;
    *(unsigned char*)&result->pad[3] = 0;
    if (args->unk1C >= 1 && ((GASEnvironment2*)args->unk18)) {
        GPtr<Item> holder; holder.p = ResolveFocus(args); Item* item=holder.p;
        ApplyFocus(args, item);
    }
}


