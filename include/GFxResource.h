#pragma once
#include <windows.h>
#include "dao_vc8_intrin.h"
class GFxResourceWeakLib;

#include "GNewOverrideBase.h"
class GFxResource : public GNewOverrideBase {
public:
    __forceinline GFxResource() throw() { *(int*)&refCount=1; weakLib=0; }
    __forceinline GFxResource(int) throw() : refCount(1), weakLib() {}
    GFxResource(const GFxResource& other) throw() { if (this != &other) { unk4 = other.unk4; unk8 = other.unk8; } }
    virtual ~GFxResource() throw() {}
    virtual void vfunction2(void* out);
    virtual int vf08();
    union { LONG unk4; int refs; volatile int refCount; };
    union { void* unk8; GFxResourceWeakLib* volatile weakLib; };
    void AddRef();
    GFxResource* FUN_00913D70(void*, int);
    void Release();
};

