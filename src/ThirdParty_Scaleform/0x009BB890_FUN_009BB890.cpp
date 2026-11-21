struct RefCount;
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct RefThingCtor { RefThingCtor* FUN_00982C00(RefCount*); };
struct Value { char type; char pad[3]; int data; char rest[8]; };
struct State { Value* cur; Value* base; Value* end; int unkC; int unk10; int page; void Pop2(); };
void __fastcall FUN_00925520(State*);
struct Context { char pad[0x23c]; RefObj* FUN_00980310(const char*, int, unsigned); };
struct Environment { char pad[8]; State stack; char pad20[0x58]; Context* context; };
void __cdecl FUN_009A44B0(Environment*, void*, RefObj**, int, int);
struct GASMovieClipLoader { char pad[16]; void FUN_009BB890(Environment*, RefCount*, int); };
// Pushes two arguments and invokes the onLoadComplete handler.
// FUNCTION: 0x009BB890
void GASMovieClipLoader::FUN_009BB890(Environment* env, RefCount* value, int code) {
 State* s = &env->stack;
 s->cur += 1;
 if (s->cur >= s->end) FUN_00925520(s);
 if (s->cur) { Value* p = s->cur; p->type = 4; p->data = code; }
 s->cur += 1;
 if (s->cur >= s->end) FUN_00925520(s);
 if (s->cur) ((RefThingCtor*)s->cur)->FUN_00982C00(value);
 void* target = this ? (char*)this+16 : 0;
 int index = (s->cur-s->base) + s->page*32-32;
 Context* context = env->context; RefObj* entry = ((Context*)((char*)context+0x23c))->FUN_00980310("onLoadComplete", 14, 0);
 ++entry->refs;
 FUN_009A44B0(env,target,&entry,2,index);
 RefObj* obj = entry; --obj->refs; if (obj->refs == 0) obj->FUN_009802B0();
 s->Pop2();
}

