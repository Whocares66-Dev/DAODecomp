struct Arg { unsigned value; };
unsigned __fastcall FUN_009AF500(void*);
void __fastcall FUN_009AF570(void*, Arg, float);
// Converts an unsigned result to a negated float and forwards it.
// FUNCTION: 0x00990990
void __fastcall FUN_00990990(void* self, void*, unsigned value) {
    unsigned result = FUN_009AF500(self);
    volatile float converted = -(float)result;
    Arg arg = { value };
    FUN_009AF570(self, arg, converted);
}
