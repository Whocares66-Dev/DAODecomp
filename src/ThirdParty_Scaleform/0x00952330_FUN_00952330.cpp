#include <windows.h>
namespace GMemory { void __stdcall Free(void*) throw(); }
struct Ref { int a,b; LONG count; char data[1]; };
int** __fastcall FUN_0090F280(int**);
struct Data;

class GFxLoader { public: int FUN_0091DD20(const char*, unsigned); void FUN_0091DDC0(void*, void*); };
bool __cdecl FUN_0094EFC0(int, void*, void*);
struct Holder { Ref* p; };
struct Args { int flags; Ref* a; Ref* b; };
__forceinline void release(Ref* p) { if (InterlockedExchangeAdd(&p->count,-1)-1 == 0) GMemory::Free(p); }
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GFxLoadVarsTask { public:
 char pad[0x18]; GFxLoader* loader; Ref* unk1C; Ref* unk20; int unk24, unk28; LONG unk2C; bool unk30;
 void FUN_00952330();
};
// Loads variables and publishes the result.
// FUNCTION: 0x00952330
void GFxLoadVarsTask::FUN_00952330() {
 Args args; args.a=unk20; args.flags=4; InterlockedExchangeAdd(&args.a->count,1);
 args.b=unk1C; InterlockedExchangeAdd(&args.b->count,1);
 Holder c; FUN_0090F280((int**)&c.p);
 loader->FUN_0091DDC0(&c, &args.flags);
 const char* filename=c.p->data; int result=loader->FUN_0091DD20(filename,0);
 if (result) unk30=FUN_0094EFC0(result,&unk24,&unk28); else unk30=true;
 InterlockedExchange(&unk2C,1);
 if (result) { typedef void (__fastcall *Release)(int, int); Release f=(*(Release**)(result+8))[1]; f(result,0); }
 release(c.p);
 release(args.b);
 release(args.a); _ReadWriteBarrier();
}




