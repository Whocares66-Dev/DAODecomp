#include <new>
#define _interlockedbittestandset vc8_interlockedbittestandset
#define _interlockedbittestandreset vc8_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
};

#include "GFxResource.h"

class GFxSharedState {
public:
    virtual ~GFxSharedState() throw() {}
    GFxSharedState() throw() {}
};

class GFxSharedStateImpl {
public:
    char pad0[0x38];
    GFxSharedStateImpl(int*) throw();
};

class GFxMovieDefImpl : public GFxResource, public GFxSharedState {
public:
    class BindTaskData {
    public:
        char pad0[0x9c];
        BindTaskData(int*, GFxMovieDefImpl*, int, int) throw();
    };

    GFxSharedStateImpl* unk10;
    int* unk14;
    int* unk18;
    BindTaskData* unk1C;

    virtual ~GFxMovieDefImpl() throw() {}
    virtual void vfunction2(void*);
    virtual int vf08();
    GFxMovieDefImpl(int*, int*, int*, int, int*, int) throw();
};

// Constructs a movie definition and its binding and shared state.
// FUNCTION: 0x0091A9C0
GFxMovieDefImpl::GFxMovieDefImpl(int* a, int* b, int* c, int d, int* e, int f) throw() {
    ((GFxMovieDefImpl volatile*)this)->unk10 = 0;
    ((GFxMovieDefImpl volatile*)this)->unk14 = 0;
    unk18 = 0;
    _ReadWriteBarrier();
    unk1C = 0;

    void* mem = GMemory::Alloc(0x9c);
    BindTaskData* p;
    if (mem) {
        ((int*)mem)[1] = 0x56471e89;
        ((unsigned*)mem)[2] = 0x9fe1234a;
        p = new(mem) BindTaskData(a, this, d, f);
    } else {
        p = 0;
    }
    if (unk1C)
        ((void (__fastcall *)(BindTaskData*, int))(((int**)((int*)unk1C)[2])[1]))(unk1C, 0);
    unk1C = p;

    if (c)
        ((void (__fastcall *)(int*))(*(int**)c[2]))(c);
    if (unk14)
        ((void (__fastcall *)(int*, int))(((int**)unk14[2])[1]))(unk14, 0);
    unk14 = c;

    if (b)
        ((void (__fastcall *)(int*))(*(int**)b[2]))(b);
    if (unk18)
        ((void (__fastcall *)(int*, int))(((int**)unk18[2])[1]))(unk18, 0);
    unk18 = b;

    mem = GMemory::Alloc(0x38);
    GFxSharedStateImpl* q;
    if (mem) {
        ((int*)mem)[1] = 0x56471e89;
        ((unsigned*)mem)[2] = 0x9fe1234a;
        q = new(mem) GFxSharedStateImpl(e);
    } else {
        q = 0;
    }
    if (unk10)
        ((void (__fastcall *)(GFxSharedStateImpl*, int))(((int**)((int*)unk10)[2])[1]))(unk10, 0);
    unk10 = q;
}
