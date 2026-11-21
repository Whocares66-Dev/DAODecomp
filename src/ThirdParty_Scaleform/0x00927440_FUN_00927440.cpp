
// best attempt, score 21 (0 = match), GPT-6.1 Terra (Codex): Best score 21, first difference +0xe7: compiler emits conditional call and shared epilogue instead of conditional tail jump; all earlier instructions match. Cached owner fixes scheduling, local RefObj pointer fixes reference decrement, and inverted conditions, explicit return, member and fastcall declarations did not produce tail jump. Check callable declarations and class identity for FUN_00980310 and FUN_00926290.
struct Movie;
struct RefCount {};
struct Value { int type; int rest[3]; Value* FUN_00982A50(const Value*); void FUN_00983360(); };
struct RefThingCtor { int type; int rest[3]; RefThingCtor* FUN_00982C00(RefCount*); void FUN_00983360(); };
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct Entry : RefObj {};
struct State { Value* current; Value* base; Value* end; char pad[8]; int count; void FUN_00926290(); };
void __fastcall FUN_00925520(State*);

struct Table { Entry* FUN_00980310(const char*, int, unsigned); };
void __cdecl FUN_009A44B0(void*, void*, Entry**, int, int);
struct MovieResult { char pad[0x9ca]; char flag; };
struct MovieData { char pad[0x14]; int field; };
struct Context { char pad[8]; State state; char pad2[0x58]; char* owner; };
struct Movie {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual MovieResult* f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual Context* f5c();
 char pad[0x68]; int unk6c; char pad70[0x40]; MovieData* data;
 void FUN_00920A60(); void FUN_00927440();
};
// Marks the movie and invokes its onChanged handler.
// FUNCTION: 0x00927440
void Movie::FUN_00927440() {
 MovieResult* result = f40();
 if (result) result->flag = 1;
 if (data->field) FUN_00920A60();
 Context* context = f5c();
 State* state;
 {
 RefThingCtor value;
 RefThingCtor* source = value.FUN_00982C00(reinterpret_cast<RefCount*>(this));
 state = &context->state;
 ++state->current;
 if (state->current >= state->end) FUN_00925520(state);
 if (state->current) state->current->FUN_00982A50((Value*)source);
 if ((unsigned char)value.type >= 5) value.FUN_00983360();
 char* owner = context->owner;
 int index = (state->current - state->base) + state->count * 32 - 32;
 Entry* entry = ((Table*)(owner + 0x23c))->FUN_00980310( "onChanged", 9, 0);
 ++entry->refs;
 FUN_009A44B0(context, &unk6c, &entry, 1, index);
 RefObj* obj = entry; obj->refs--; if (obj->refs == 0) obj->FUN_009802B0();
 }
 if ((unsigned char)state->current->type >= 5) state->current->FUN_00983360();
 --state->current;
 if (state->current < state->base) state->FUN_00926290();
}




