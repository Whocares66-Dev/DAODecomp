#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct Obj;
struct ObjOps {
    void* unk0;
    void (__fastcall *func)(Obj* self, int arg);
};
struct Obj {
    int unk0;
    int unk4;
    ObjOps* ops;
};

struct Holder {
    int kind;
    union {
        GFxResource* res;
        Obj* obj;
    };
};

// Releases the held resource according to the kind tag.
// FUNCTION: 0x009131C0
void __fastcall FUN_009131C0(Holder* h)
{
    if (h->kind == 1) {
        h->res->Release();
        return;
    }
    if (h->kind >= 2) {
        h->obj->ops->func(h->obj, 0);
    }
}
