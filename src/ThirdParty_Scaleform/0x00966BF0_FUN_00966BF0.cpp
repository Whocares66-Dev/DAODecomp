class ScaleformTarget;
class ScaleformOwner { public: ScaleformTarget* Method(ScaleformTarget*); };
struct Outer;
struct Inner { virtual void v0(); virtual void v1(); virtual int GetType(); Outer* ToOuter(); };
class ScaleformWrapper {
public:
    char pad0[0x9c]; ScaleformTarget* target;
    char padA0[0x11c]; ScaleformOwner* owner;
    Outer* FUN_00966BF0();
};
// Checks the owner, then converts the returned target subobject to its outer object.`r`n// FUNCTION: 0x00966BF0
Outer* ScaleformWrapper::FUN_00966BF0() {
    if (owner != 0) {
        ScaleformTarget* p = owner->Method(target);
        if (p != 0) return ((Inner*)((char*)p + 0x6c))->ToOuter();
    }
    return 0;
}
