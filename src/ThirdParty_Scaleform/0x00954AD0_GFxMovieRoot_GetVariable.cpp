#include <float.h>
#include <intrin.h>
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); };
struct Value { unsigned char type; int a,b,c; void FUN_00983360(); };
struct Data { void FUN_00934A90(unsigned); };
struct State { char pad[8]; Data data; char padC[12]; int unk18; };
struct FUN_00939720Receiver { char pad[0x78]; struct Context { char pad[0x23c]; FUN_009804B0Receiver receiver; } *unk78; bool FUN_0093D7E0(RefObj**, Value*, int,int,int,int); };
struct Interface { virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual FUN_00939720Receiver* f23(); };
__forceinline void release(RefObj* r) { int* count=&r->refs; --*count; _ReadWriteBarrier(); if (*count==0) r->FUN_009802B0(); }
class GFxMovieRoot { public: char pad[0x24]; Interface* unk24; char pad28[0x9d8-0x28]; State* unk9D8; void FUN_00954910(FUN_00939720Receiver*,Value*,void*); bool GetVariable(void*, const char*); };
// FUNCTION: 0x00954AD0
bool GFxMovieRoot::GetVariable(void* out, const char* name) {
 if (!unk24 || !out) return false;
 unsigned old, temp;
 _controlfp_s(&old,0,0); _controlfp_s(&temp,0,0x30000);
 FUN_00939720Receiver* p=unk24->f23();
 RefObj* ref;
 
 void* context = p->unk78; ref=((FUN_009804B0Receiver*)((char*)context + 0x23c))[0].FUN_009804B0(name); ++ref->refs;
 unk9D8->unk18=0; unk9D8->data.FUN_00934A90(1);
 Value value; value.type=0;
 if (p->FUN_0093D7E0(&ref,&value,0,0,0,0)) {
   FUN_00954910(p,&value,out);
   if(value.type>=5) value.FUN_00983360();
   release(ref); _controlfp_s((unsigned*)&name,old,0x30000); return true;
 }
 if(value.type>=5) value.FUN_00983360();
 release(ref); _controlfp_s((unsigned*)&name,old,0x30000); return false;
}


