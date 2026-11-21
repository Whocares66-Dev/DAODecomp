struct State { char pad0[4]; char* result; char pad8[16]; char* context; int count; };
void __fastcall FUN_00983360(char*);
int __fastcall FUN_00930D10(char*);
char* __fastcall FUN_00983430(State*, void*, unsigned);
double __fastcall FUN_00983A20(char*, void*, char*);
char __cdecl FUN_009BF6E0(int, unsigned, unsigned);
void __cdecl FUN_00933510(char*, const char*);
// Clears the result and dispatches a cursor type request.
// FUNCTION: 0x009BF730
void FUN_009BF730(State* p) {
    char* result = p->result;
    FUN_00983360(result);
    *result = 0;
    int handler = FUN_00930D10(p->context);
    unsigned a = 0;
    if (p->count > 0) a = (unsigned)((double (__thiscall *)(char*, char*))FUN_00983A20)(((char* (__thiscall *)(State*, unsigned))FUN_00983430)(p, 0), p->context);
    unsigned b = 0;
    if (p->count >= 2) b = (unsigned)((double (__thiscall *)(char*, char*))FUN_00983A20)(((char* (__thiscall *)(State*, unsigned))FUN_00983430)(p, 1), p->context);
    if (!FUN_009BF6E0(handler, b, a)) FUN_00933510(p->context, "Warning: no user event handler interface is installed; Mouse.setCursorType failed.\n");
}

