struct Value { unsigned char type; char pad[3]; bool value; };
void __fastcall FUN_00983360(Value*);
struct Ime;
struct ImeVtable { void* pad[4]; bool (__thiscall *enabled)(Ime*); };
struct ImeRelease { void* unused; void (__fastcall *release)(Ime*, int); };
struct Ime { ImeVtable* vtable; int unk4; ImeRelease* unk8; };
struct State;
struct StateVtable { void* pad[3]; Ime* (__thiscall * volatile get)(State*, int); };
struct State { virtual void f0(); virtual void f1(); virtual void f2(); virtual Ime* get(int); };
__forceinline Ime* getState(State* state, StateVtable* vt) { return vt->get(state, 0x1a); }
struct Context { int pad[4]; State state; };
Context* __fastcall FUN_00930D10(char*);
struct Args { int unk0; Value* result; int pad[4]; char* context; };
class GASImeCtorFunction { public: static void getEnabled(Args*); };
// FUNCTION: 0x009CAF10
void GASImeCtorFunction::getEnabled(Args* args) {
    if (args->context) {
        Context* context = FUN_00930D10(args->context);
        State* state = &context->state; Ime* ime = state->get(0x1a);
        if (ime) {
            bool enabled = ime->vtable->enabled(ime);
            Value* result = args->result;
            FUN_00983360(result);
            result->value = enabled;
            result->type = 2;
            ime->unk8->release(ime, 0);
        }
    }
}









