#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)

inline GFxResource::~GFxResource() {}

struct GMemory { static void __stdcall Free(void* ptr); };

struct RefBuf { int a; int b; volatile LONG refCount; };

struct RefPtr {
    RefBuf* p;
};
static __forceinline void ReleaseBuf(RefBuf* p) {
    LONG n = InterlockedExchangeAdd(&p->refCount, -1) - 1;
    if (n == 0)
        GMemory::Free(p);
}

struct GFxEditTextCharacterDef : GFxResource {
    int unk0C;
    int lib;
    GFxResource* pLib;
    char pad[0x48 - 0x18];
    RefPtr a;
    RefPtr b;
    virtual ~GFxEditTextCharacterDef() throw();
    virtual int vf08();
};

// FUNCTION: 0x009206C0
GFxEditTextCharacterDef::~GFxEditTextCharacterDef() throw() {
    ReleaseBuf(b.p);
    ReleaseBuf(a.p);
    if (!lib) {
        if (pLib) pLib->Release();
    }
}

