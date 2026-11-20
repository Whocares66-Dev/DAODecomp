struct ScaleformResult { int FUN_00934930(void*, int); };
struct ScaleformTarget {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual ScaleformResult* f5c();
};
struct ScaleformOwner { int pad[9]; ScaleformTarget* unk24; int FUN_0094D400(void*); };
// Returns the result of forwarding the argument through the object at +0x24.
// FUNCTION: 0x0094D400
int ScaleformOwner::FUN_0094D400(void* p) {
    if (!unk24) return 0;
    return unk24->f5c()->FUN_00934930(p, 0);
}
