struct Value { unsigned char type; char pad[3]; bool value; };
void __fastcall FUN_00983360(Value*);
struct Ime;
struct ImeVtable { void* pad; bool (__thiscall *setConversionMode)(Ime*, unsigned); };
struct ImeRelease { void* unused; void (__fastcall *release)(Ime*, int); };
struct Ime { ImeVtable* vtable; int unk4; ImeRelease* unk8; };
struct State { virtual void f0(); virtual void f1(); virtual void f2(); virtual Ime* get(int); };
struct Context { int pad[4]; State state; };
Context* __fastcall FUN_00930D10(char*);
struct Args { int unk0; Value* result; int pad[4]; char* context; };
char* __fastcall FUN_00983430(Args*, void*, unsigned);
double __fastcall FUN_00983A20(char*, void*, char*);
__forceinline bool invoke(Ime* ime, bool (__thiscall **slot)(Ime*, unsigned), Args* args) { return (*slot)(ime, (unsigned)((double (__thiscall *)(char*, char*))FUN_00983A20)(((char* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0), args->context)); }
class GASImeCtorFunction { public: static void setConversionMode(Args*); };
// FUNCTION: 0x009CADE0
void GASImeCtorFunction::setConversionMode(Args* args) {
    if (args->context) {
        Context* context = FUN_00930D10(args->context);
        State* state = &context->state;
        Ime* ime = state->get(0x1a);
        bool enabled = false;
        if (ime) enabled = invoke(ime, &ime->vtable->setConversionMode, args);
        Value* result = args->result;
        FUN_00983360(result);
        result->type = 2;
        result->value = enabled;
        if (ime) ime->unk8->release(ime, 0);
    }
}

