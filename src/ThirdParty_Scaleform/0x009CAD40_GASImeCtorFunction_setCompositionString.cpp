struct RefObj { char* unk0; int pad[2]; int unkC; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[3]; bool value; };
void __fastcall FUN_00983360(Value*);
struct Ime;
struct ImeVtable { void* pad[8]; bool (__thiscall *setCompositionString)(Ime*, char*); };
struct ImeRelease { void* unused; void (__fastcall *release)(Ime*, int); };
struct Ime { ImeVtable* vtable; int unk4; ImeRelease* unk8; };
struct State { virtual void f0(); virtual void f1(); virtual void f2(); virtual Ime* get(int); };
struct Context { int pad[4]; State state; };
Context* __fastcall FUN_00930D10(char*);
struct Args { int unk0; Value* result; int pad[4]; char* context; };
struct Entry { RefObj** FUN_00983980(RefObj**, char*, int); };
Entry* __fastcall FUN_00983430(Args*, void*, unsigned);
class GASImeCtorFunction { public: static void setCompositionString(Args*); };
// FUNCTION: 0x009CAD40
void GASImeCtorFunction::setCompositionString(Args* args) {
    if (args->context) {
        Context* context = FUN_00930D10(args->context);
        State* state = &context->state;
        Ime* ime = state->get(0x1a);
        bool enabled = false;
        if (ime) {
            RefObj* ref;
            char* text = (*((Entry* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983980(&ref, args->context, -1))->unk0;
            enabled = ime->vtable->setCompositionString(ime, text);
            RefObj* p = ref; if (--p->unkC == 0) p->FUN_009802B0();
        }
        Value* result = args->result;
        FUN_00983360(result);
        result->type = 2;
        result->value = enabled;
        if (ime) ime->unk8->release(ime, 0);
    }
}


