typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c();
    virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c();
    virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c();
    virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c();
    virtual void f90(); virtual void f94(); virtual bool f98();
    int pad[109];
    int unk1B8;
    int FUN_00965460();
} Context;

// Returns the field at +0x1b8 if the virtual check is false.
// FUNCTION: 0x00965460
int Context::FUN_00965460() {
    if (unk1B8 && !f98()) return unk1B8;
    return 0;
}
