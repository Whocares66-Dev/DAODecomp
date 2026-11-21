#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct Entry : RefObj {};
struct Value { unsigned char type; char pad[3]; union { int value; Entry* entry; }; char rest[8]; void FUN_00982C00(void*); };
struct State { Value* current; Value* base; Value* end; int unkC; int unk10; int page; };
struct Strings { Entry* FUN_00980310(const char*, int, unsigned); };
struct Context { char pad[0x23c]; Strings strings; };
struct Environment { char pad[8]; State state; char pad20[0x58]; Context* context; };
void __fastcall FUN_00925520(State*);
void __fastcall FUN_00938630(State*);

void __cdecl FUN_009A44B0(Environment*, void*, Entry**, int, int);
__forceinline void Release(Entry* p) { int* refs = &p->refs; --*refs; _ReadWriteBarrier(); if (*refs == 0) p->FUN_009802B0(); }
__forceinline void* Adjust(void* p) { if (p) return (char*)p + 16; return 0; }
__forceinline Entry* Intern(Context* c, const char* text, int length) { return c->strings.FUN_00980310(text, length, 0); }
__forceinline void Dispatch(Environment* env, void* obj, int index) {
 Entry* name = Intern(env->context, "onLoadError", 11);
 ++name->refs;
 FUN_009A44B0(env, obj, &name, 3, index);
 Release(name);
}
class GASMovieClipLoader { public: char pad[0x10]; void FUN_009BB960(Environment*, void*, const char*, int); };
// Pushes load-error arguments and dispatches the onLoadError event.
// FUNCTION: 0x009BB960
void GASMovieClipLoader::FUN_009BB960(Environment* env, void* arg, const char* text, int code) {
 State* s = &env->state;
 s->current++;
 if (s->current >= s->end) FUN_00925520(s);
 Value* v = s->current;
 if (v) { v->type = 4; v->value = code; }
 Context* context = env->context; Entry* e = context->strings.FUN_00980310(text, strlen(text), 0);
 ++e->refs;
 s->current++;
 if (s->current >= s->end) FUN_00925520(s);
 v = s->current;
 if (v) { v->type = 5; v->entry = e; ++e->refs; }
 if (!--e->refs) e->FUN_009802B0();
 s->current++;
 if (s->current >= s->end) FUN_00925520(s);
 if (s->current != 0) s->current->FUN_00982C00(arg);
 void* obj = Adjust(this);
 int index = (s->current - s->base) + s->page * 32 - 32;
 Dispatch(env, obj, index);
 FUN_00938630(s);
}


