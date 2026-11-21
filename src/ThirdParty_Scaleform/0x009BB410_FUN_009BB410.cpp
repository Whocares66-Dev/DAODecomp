struct RefCount;
struct Value { unsigned char type; char pad[15]; void FUN_00983360(); void FUN_00982C00(RefCount*); };
struct State { Value* current; Value* base; Value* end; int unkC; int unk10; int page; };
void __fastcall FUN_00925520(State*);
void __fastcall FUN_00926290(State*);
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct Entry : RefObj {};
struct StringManager { Entry* FUN_00980310(const char*, int, unsigned); };
struct Env { char pad[8]; State state; char pad20[0x58]; unsigned* unk78; };
void __cdecl FUN_009A44B0(Env*, void*, Entry**, int, int);
class GASMovieClipLoader { public: char pad[16]; void FUN_009BB410(Env*, RefCount*); };
// Pushes a value and dispatches the onLoadStart event.
// FUNCTION: 0x009BB410
void GASMovieClipLoader::FUN_009BB410(Env* env, RefCount* value) {
 State* s = &env->state;
 s->current++;
 if (s->current >= s->end) FUN_00925520(s);
 if (s->current) s->current->FUN_00982C00(value);
 void* object = this ? (char*)this + 16 : 0;
 unsigned* root = env->unk78;
 int index = (s->current - s->base) - 32 + s->page * 32;
 Entry* entry = ((StringManager*)((char*)root + 0x23c))->FUN_00980310("onLoadStart", 11, 0);
 ++entry->refs;
 FUN_009A44B0(env, object, &entry, 1, index);
 Entry* t = entry; t->refs -= 1; if (t->refs == 0) t->FUN_009802B0();
 if (s->current->type >= 5) s->current->FUN_00983360();
 --s->current;
 if (s->current < s->base) FUN_00926290(s);
}


