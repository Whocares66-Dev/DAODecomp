#include <windows.h>

struct GMemory { static void __stdcall Free(void* ptr); };

struct GFxResource {
    int unk04;
    int unk08;
    int unk0C;
    int lib;
    GFxResource* pLib;
    void Release() throw();
    virtual ~GFxResource() throw() {
    }
    char pad[0x48 - 0x18];
};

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
    RefPtr a;
    RefPtr b;
    virtual ~GFxEditTextCharacterDef() throw();
};

// FUNCTION: 0x009206C0
GFxEditTextCharacterDef::~GFxEditTextCharacterDef() throw() {
    ReleaseBuf(b.p);
    ReleaseBuf(a.p);
    if (!lib) {
        if (pLib) pLib->Release();
    }
}
