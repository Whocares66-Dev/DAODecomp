#include <intrin.h>
struct Outer {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual int v5C();
};
struct Inner {
    virtual void v00(); virtual void v04(); virtual int GetType();
    Outer* ToOuter();
};
class GFxCharacter {
public:
    char pad0[0x24];
    GFxCharacter* parent;
    char pad28[0x44];
    Inner inner;
    int FUN_0097B180();
};
// Finds an ancestor of type 2 and forwards its virtual operation.
// FUNCTION: 0x0097B180
int GFxCharacter::FUN_0097B180()
{
    GFxCharacter* p;
    if (!parent)
        goto zero;
    p = parent;
    while (p) {
        if (p->inner.GetType() == 2)
            break;
        p = p->parent;
        if (!p) {
            _ReadBarrier();
            return 0;
        }
    }
    _ReadWriteBarrier();
    if (!p) {
zero:
        _WriteBarrier();
        return 0;
    }
    return p->inner.ToOuter()->v5C();
}
