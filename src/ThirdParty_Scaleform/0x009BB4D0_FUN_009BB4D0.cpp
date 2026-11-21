struct RefCount;
struct RefThingCtor { int type; int a,b,c; RefThingCtor* FUN_00982C00(RefCount*); };
struct State { RefThingCtor* cur; RefThingCtor* base; RefThingCtor* end; int unkC; int unk10; int page; };
struct Value { int a,b,c,d; void FUN_00983360(); };
struct RefObj { int a,b,c,refs; void FUN_009802B0(); __forceinline void Release() { --refs; if (!refs) FUN_009802B0(); } };
struct Entry { int a,b,c,refs; };
struct GASMovieClipLoader { char pad[16]; void FUN_009BB4D0(void*, RefCount*); };
struct GASEnvironment { char pad[8]; State state; char pad20[0x78-0x20]; char* unk78; };
void __fastcall FUN_00925520(State*);
void __fastcall FUN_00926290(State*);
Entry* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
void __cdecl FUN_009A44B0(GASEnvironment*, void*, Entry**, int, int);
// Pushes a value and dispatches the onLoadInit callback.
// FUNCTION: 0x009BB4D0
void GASMovieClipLoader::FUN_009BB4D0(void* p, RefCount* value) {
 GASEnvironment* env = (GASEnvironment*)p;
 State* s = &env->state;
 s->cur++;
 if (s->cur >= s->end) FUN_00925520(s);
 if (s->cur) s->cur->FUN_00982C00(value);
 void* target = this ? (char*)this + 16 : 0;
 char* table = env->unk78;
 int index = (s->cur - s->base) + (s->page - 1) * 32;
 Entry* entry = ((Entry* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)((unsigned**)(table + 0x23c), "onLoadInit", 10, 0);
 ++entry->refs;
 FUN_009A44B0(env, target, &entry, 1, index);
 ((RefObj*)entry)->Release();
 if (*(unsigned char*)s->cur >= 5) ((Value*)s->cur)->FUN_00983360();
 --s->cur;
 if (s->cur < s->base) FUN_00926290(s);
}






