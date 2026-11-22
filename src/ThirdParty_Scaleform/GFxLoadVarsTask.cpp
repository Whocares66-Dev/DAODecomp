#include "../../include/GFxLoadVarsTask.h"

// These headers describe different generations of the reference-count base.
// Keep the task's compact base layout, and isolate the loader's larger base.
#define GRefCountBaseImpl LoaderRefCountBaseImpl
#define GRefCountBase LoaderRefCountBase
#include "GFxLoader.h"
#undef GRefCountBase
#undef GRefCountBaseImpl

extern "C" void _ReadWriteBarrier();

int** __fastcall FUN_0090F280(int**);

namespace GMemory {
void __stdcall Free(void*) throw();
}

struct Data;

// The task owns a load-state context, not the public GFxLoader facade.
class LoadStateContext { public: int FUN_0091DD20(const char*, unsigned); void FUN_0091DDC0(void*, void*); };

bool __cdecl FUN_0094EFC0(int, void*, void*);

struct Holder { Ref* p; };

struct Args { int flags; Ref* a; Ref* b; };

__forceinline void release(Ref* p) { if (InterlockedExchangeAdd(&p->count,-1)-1 == 0) GMemory::Free(p); }

// From src/ThirdParty_Scaleform/0x0094DF30_FUN_0094DF30.cpp
// FUNCTION: 0x0094DF30
GFxLoadVarsTask::GFxLoadVarsTask(Owner* owner, Ref** a, Ref** b) throw() {
    if (owner) owner->unk8->addRef(owner);
    unk18 = owner;
    unk1C = *a;
    InterlockedExchangeAdd(&unk1C->count, 1);
    unk20 = *b;
    InterlockedExchangeAdd(&unk20->count, 1);
    FUN_0090F280(&unk24);
    unk28 = 0; _ReadWriteBarrier();
    unk2C = 0;
    unk30 = false;
}

// From src/ThirdParty_Scaleform/0x00952330_FUN_00952330.cpp
// FUNCTION: 0x00952330
void GFxLoadVarsTask::FUN_00952330() {
 Args args; args.a=unk20; args.flags=4; InterlockedExchangeAdd(&args.a->count,1);
 args.b=unk1C; InterlockedExchangeAdd(&args.b->count,1);
 Holder c; FUN_0090F280((int**)&c.p);
 reinterpret_cast<LoadStateContext*>(unk18)->FUN_0091DDC0(&c, &args.flags);
 const char* filename=c.p->data; int result=reinterpret_cast<LoadStateContext*>(unk18)->FUN_0091DD20(filename,0);
 if (result) unk30=FUN_0094EFC0(result,&unk24,&unk28); else unk30=true;
 InterlockedExchange(&unk2C,1);
 if (result) { typedef void (__fastcall *Release)(int, int); Release f=(*(Release**)(result+8))[1]; f(result,0); }
 release(c.p);
 release(args.b);
 release(args.a); _ReadWriteBarrier();
}
