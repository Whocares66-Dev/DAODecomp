// The VC8 SDK and CRT declare these intrinsics with different signatures.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct HashNode { unsigned flags; };
struct InputThing { HashNode* node; };
struct HashThing { HashNode* node; unsigned mask; };
struct ResourceValue { int type; GFxResource* resource; };
struct ResultThing { HashThing** owner; unsigned index; };
struct Pair { InputThing* key; ResourceValue* value; };
struct ThisThing {
    ResultThing* FUN_00918F60(ResultThing*, InputThing**);
    void FUN_0091B140(Pair*, unsigned);
    void FUN_0091D0D0(InputThing*, ResourceValue*);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
// Updates a resource value for a key, inserting it when absent.
// FUNCTION: 0x0091D0D0
void ThisThing::FUN_0091D0D0(InputThing* input, ResourceValue* value) {
    InputThing* key = input;
    ResultThing result;
    FUN_00918F60(&result, &key);
    HashThing** owner = result.owner;
    if (!owner || !*owner) goto insert;
    _ReadWriteBarrier();
    if (result.index <= (*owner)->mask) {
        ResourceValue* target = (ResourceValue*)((char*)*owner + (result.index + 1) * 16);
        if (value->type == 0 && value->resource) ((GRefCountBaseImpl*)value->resource)->AddRef();
        if (target->type == 0 && target->resource) target->resource->Release();
        *target = *value;
        return;
    }
insert:
    Pair* pair = (Pair*)&result;
    pair->value = value;
    _ReadWriteBarrier();
    HashNode* node = input->node;
    unsigned length = node->flags & 0x7fffffff;
    const unsigned char* __restrict text = (const unsigned char*)node + 12;
    pair->key = input;
    unsigned hash = FUN_0090F100(text, length, 0x1505);
    FUN_0091B140(pair, hash);
}


