struct GASValue { unsigned char type; unsigned char p1, p2, p3; int v1, v2, v3; GASValue* FUN_00983020(GASValue*, unsigned); void FUN_00983360(); };
struct State { int a, b, c; };
void __fastcall FUN_00980BF0(State*);
// The receiver class is unknown; use a thiscall function pointer for its ABI.
int FUN_0093A8F0();
typedef int (__thiscall *InvokeFunction)(void*, GASValue*, int, int);
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual bool f6(void*, int, GASValue*); };
struct Object { int a, b, c, d; Interface iface; };
// Looks up a value and forwards callable values for processing.
// FUNCTION: 0x0093ACF0
int __fastcall FUN_0093ACF0(void* self, void*, Object* object, int a, int b, int c) {
    GASValue value;
    State state;
    value.type = 0;
    if (object->iface.f6(self, a, &value) && (value.type == 8 || value.type == 11)) {
        int result = ((InvokeFunction)FUN_0093A8F0)(self, value.FUN_00983020((GASValue*)&state, (unsigned)self), b, c);
        FUN_00980BF0(&state);
        if (value.type >= 5) value.FUN_00983360();
        return result;
    }
    if (value.type >= 5) value.FUN_00983360();
    return 0;
}

