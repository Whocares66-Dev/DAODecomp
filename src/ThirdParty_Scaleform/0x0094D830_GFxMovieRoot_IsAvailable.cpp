#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct RefObj { int unk0[3]; int unkC; void FUN_009802B0(); };
struct FUN_009804B0Receiver { int FUN_009804B0(const char*); };
struct GFxMovieRoot;
struct FUN_00939720Receiver {
    char pad0[0x78];
    struct { char pad0[0x23c]; FUN_009804B0Receiver unk23C; } *unk78;
    bool FUN_00939720(RefObj**, int);
};
__forceinline void release(RefObj* r) { int* count = &r->unkC; --*count; _ReadWriteBarrier(); if (*count == 0) r->FUN_009802B0(); }
class GFxMovieRoot {
public:
    char pad0[0x24];
    struct {
        virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03();
        virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
        virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
        virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual void f21(); virtual void f22();
        virtual FUN_00939720Receiver* f23();
    } *unk24;
    bool IsAvailable(const char*);
};
// FUNCTION: 0x0094D830
bool GFxMovieRoot::IsAvailable(const char* name)
{
    if (!unk24) return false;
    FUN_00939720Receiver* p = unk24->f23();
    void* context = p->unk78;
    RefObj* ref = (RefObj*)((FUN_009804B0Receiver*)((char*)context + 0x23c))[0].FUN_009804B0(name);
    ++ref->unkC;
    bool result = p->FUN_00939720(&ref, 0);
    release(ref);
    return result;
}
