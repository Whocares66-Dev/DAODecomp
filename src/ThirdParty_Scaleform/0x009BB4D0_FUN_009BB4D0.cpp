#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct RefCount;
struct RefThingCtor { int type; int a,b,c; RefThingCtor* FUN_00982C00(RefCount*); };
struct RefObj { int a,b,c,refs; void FUN_009802B0(); __forceinline void Release() { --refs; if (!refs) FUN_009802B0(); } };
struct GASMovieClipLoader { char pad[16]; void FUN_009BB4D0(void*, RefCount*); };
void __fastcall FUN_00925520(State*);
void __fastcall FUN_00926290(State*);
Entry* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
void __cdecl FUN_009A44B0(GASEnvironment*, void*, Entry**, int, int);
// Pushes a value and dispatches the onLoadInit callback.
// FUNCTION: 0x009BB4D0
void GASMovieClipLoader::FUN_009BB4D0(void* p, RefCount* value) {
 GASEnvironment* env = (GASEnvironment*)p;
 // The cursor block begins at +8 within the header's stack storage.
 State* s = (State*)env->stack.pad;
 RefThingCtor*& cur = *(RefThingCtor**)s;
 RefThingCtor*& base = *(RefThingCtor**)((char*)s + 4);
 RefThingCtor*& end = *(RefThingCtor**)((char*)s + 8);
 int& page = *(int*)((char*)s + 20);
 cur++;
 if (cur >= end) FUN_00925520(s);
 if (cur) cur->FUN_00982C00(value);
 void* target = this ? (char*)this + 16 : 0;
 char* table = (char*)env->unk78;
 int index = (cur - base) + (page - 1) * 32;
 Entry* entry = ((Entry* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)((unsigned**)(table + 0x23c), "onLoadInit", 10, 0);
 ++((RefObj*)entry)->refs;
 FUN_009A44B0(env, target, &entry, 1, index);
 ((RefObj*)entry)->Release();
 if (*(unsigned char*)cur >= 5) ((Value*)cur)->FUN_00983360();
 --cur;
 if (cur < base) FUN_00926290(s);
}






