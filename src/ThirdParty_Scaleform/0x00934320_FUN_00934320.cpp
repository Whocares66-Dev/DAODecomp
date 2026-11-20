struct State { int pad[6]; int* args; int argCount;  };
void __cdecl FUN_009333D0(int*, const char*);
struct FUN_00934200Class { bool FUN_00934200(unsigned); };
char* __fastcall FUN_00983430(State*, void*, unsigned);
typedef char* (__thiscall *Lookup)(State*, unsigned);
struct Reader { int FUN_00983C00(int*); };
struct Output { void FUN_00983360(); };

// Checks a key code and stores the resulting boolean.
// FUNCTION: 0x00934320
void FUN_00934320(State* self) {
 if (self->argCount < 1) { FUN_009333D0(self->args, "Error: KeyIsDown needs one Argument (the key code)\n"); return; }
 int result = ((Reader*)((Lookup)FUN_00983430)(self, 0))->FUN_00983C00(self->args);
 FUN_00934200Class* state = self->pad[2] ? (FUN_00934200Class*)(self->pad[2] - 0x10) : 0;
 bool down = state->FUN_00934200(result);
 Output* output = (Output*)self->pad[1];
 output->FUN_00983360();
 ((char*)output)[4] = down;
 ((char*)output)[0] = 2;
}


