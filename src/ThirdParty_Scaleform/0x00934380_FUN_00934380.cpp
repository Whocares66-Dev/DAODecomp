struct State { int pad0[1]; void* output; int pad8; int pad0c[3]; int* args; int argCount; };
void FUN_009333D0(int*, const char*);
char* __fastcall FUN_00983430(State*, void*, unsigned);
typedef char* (__thiscall *Lookup)(State*, unsigned);
struct Operand { int FUN_00983C00(int*); };
struct Holder { unsigned char Run(unsigned); };
struct Value { void FUN_00983360(); };
// Forwards a parsed key argument into a key toggle check and records the result.
// FUNCTION: 0x00934380
void FUN_00934380(State* self) {
    if (self->argCount < 1) {
        FUN_009333D0(self->args, "Error: KeyIsToggled needs one Argument (the key code)\n");
        return;
    }
    int result = ((Operand*)((Lookup)FUN_00983430)(self, 0))->FUN_00983C00(self->args);
    char* state = *(char**)((char*)self + 8);
    Holder* owner = state ? (Holder*)(state - 0x10) : 0;
    unsigned char toggled = owner->Run(result);
    Value* output = (Value*)self->output;
    output->FUN_00983360();
    ((char*)output)[4] = toggled;
    ((char*)output)[0] = 2;
}

