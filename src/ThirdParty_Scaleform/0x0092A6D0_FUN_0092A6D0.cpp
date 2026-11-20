#include <string.h>
struct RefObj { void* unk0; void* unk4; RefObj* unk8; int unkC; void FUN_009802B0(); };
void __fastcall FUN_009808A0(int*);
struct Store { RefObj* FUN_00980310(const char*, unsigned, int); };
struct Context { char pad[0x10]; char inner[0x22c]; Store store; };
struct ContextOwner { Context* context; unsigned char unk4; bool FUN_0092A6D0(RefObj**, const char*); };
__forceinline RefObj* lookup(char* base, const char* text) { return ((Store*)(base + 0x22c))->FUN_00980310(text, strlen(text), 0); }
// Compares an interned string with an existing string, optionally ignoring case.
// FUNCTION: 0x0092A6D0
bool ContextOwner::FUN_0092A6D0(RefObj** value, const char* text) {
    bool sensitive = unk4 > 6;
    RefObj* p = lookup(context->inner, text);
    ++p->unkC;
    bool result;
    if (sensitive) result = p == *value;
    else {
        if (!p->unk8) FUN_009808A0((int*)p);
        if (!(*value)->unk8) FUN_009808A0((int*)*value);
        result = p->unk8 == (*value)->unk8;
    }
    if (--p->unkC == 0) p->FUN_009802B0();
    return result;
}

