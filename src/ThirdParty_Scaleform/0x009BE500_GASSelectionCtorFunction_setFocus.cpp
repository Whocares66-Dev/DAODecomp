#include <intrin.h>
#include "GASObjectInterface.h"
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ItemVTable { void* pad[45]; bool (__thiscall *isFocusable)(Item*); };
struct Item { ItemVTable* vtable; int unk4; ItemOps* unk8; };
struct RefObj { int pad[3]; int count; void FUN_009802B0(); };
struct Context { void FUN_009535A0(Item*); };
struct GASEnvironment2 { bool FUN_0093D340(void*, int, int); };
struct GASFnCall { int unk0; GASValue* result; char pad8[16]; GASEnvironment2* env; int nargs; GASValue* FUN_00983430(unsigned); };
struct GASSelectionCtorFunction { static void setFocus(GASFnCall*); };
struct RefThingCtor { Item* FUN_00982CA0(GASEnvironment2*); };
struct TextRef { int* text; GASValue* value; int a,b,c,d; };
Context* __fastcall FUN_00930D10(GASEnvironment2*);
GASValue* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);
struct ValueEx : GASValue { int* FUN_00983980(RefObj**, GASEnvironment2*, int); };
__declspec(nothrow) __forceinline void ApplyFocus(GASFnCall* args, Item* item) { GASValue* result;
        if (item) {
            if (item->vtable->isFocusable(item)) {
                FUN_00930D10(args->env)->FUN_009535A0(item);
                result = args->result;
                result->FUN_00983360();
                result->type = 2;
                *(unsigned char*)&result->data0 = 1;
            }

        } else {
            FUN_00930D10(args->env)->FUN_009535A0(0);
            result = args->result;
            result->FUN_00983360();
            result->type = 2;
            *(unsigned char*)&result->data0 = 1;
        }
}
__declspec(nothrow) __forceinline Item* ResolveFocus(GASFnCall* args) { Item* item=0;
        if (args->FUN_00983430(0)->type == 5) {
            RefObj* ref;
            GASValue value;
            value.type = 0;
            TextRef text;
            text.text = ((ValueEx*)args->FUN_00983430(0))->FUN_00983980(&ref, args->env, -1);
            text.value = &value;
            text.a = 0; text.b = 0; text.c = 0; text.d = 0;
            bool found = args->env->FUN_0093D340(&text, 0, 0);
            RefObj* tmp = ref; int* count = &tmp->count; --*count; _ReadWriteBarrier(); if (*count == 0) tmp->FUN_009802B0();
            if (found && value.type == 7) {
                item = ((RefThingCtor*)&value)->FUN_00982CA0(args->env);
                if (item) item->unk8->first(item);
            }
            if (value.type >= 5) value.FUN_00983360();
        } else {
            item = ((RefThingCtor*)args->FUN_00983430(0))->FUN_00982CA0(args->env);
            if (item) item->unk8->first(item);
        }
return item; }
template<class T> struct GPtr { T* p; GPtr() : p(0) {} ~GPtr() throw() { if (p) p->unk8->second(p,0); } };
// FUNCTION: 0x009BE500
void GASSelectionCtorFunction::setFocus(GASFnCall* args) {
    GASValue* result = args->result;
    result->FUN_00983360();
    result->type = 2;
    *(unsigned char*)&result->data0 = 0;
    if (args->nargs >= 1 && args->env) {
        GPtr<Item> holder; holder.p = ResolveFocus(args); Item* item=holder.p;
        ApplyFocus(args, item);
    }
}


