#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct Object;
struct ObjectVTable { void* unk0; void (__fastcall *unk4)(Object*, int); };
struct Object { int unk0, unk4; ObjectVTable* unk8; GRefCountBaseImpl* GetRef(); };
// Resolves and retains a reference, caching success or failure.
// FUNCTION: 0x0090B860
GRefCountBaseImpl* __fastcall FUN_0090B860(int* value) {
    if (value[0] == 1) {
        ((GRefCountBaseImpl*)value[1])->AddRef();
        return (GRefCountBaseImpl*)value[1];
    }
    if (value[0] == 4) return 0;
    Object* obj = (Object*)value[1];
    GRefCountBaseImpl* ref = obj->GetRef();
    if (ref) {
        value[0] = 1;
        value[1] = (int)ref;
        ref->AddRef();
        obj->unk8->unk4(obj, 0);
        return ref;
    }
    value[0] = 4;
    return 0;
}
