#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Ref { int pad[3]; int count; void FUN_009802B0(); };
struct GASObject {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual bool f6(int, void*, Ref*);
    bool FUN_0099AE60(int, GASObject*, Ref*);
    void* FUN_00983980(Ref**, int, int);
};
// Converts the supplied value and forwards it to virtual slot 6.
// FUNCTION: 0x0099AE60
bool GASObject::FUN_0099AE60(int a, GASObject* context, Ref* value) {
    bool result = f6(a, context->FUN_00983980(&value, a, -1), value);
    Ref* p = value;
    --p->count;
    _ReadWriteBarrier();
    if (p->count == 0) p->FUN_009802B0();
    return result;
}
