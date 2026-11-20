struct Value {
    unsigned char type;
    unsigned char pad1, pad2, pad3; int pad4, pad8, padc;
    void* FUN_00983120(int);
    void FUN_00983360() throw();

};
struct Target {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38();
    virtual void f3c(void*, void*);
};
struct Result { char pad[0x78]; Target target; };
struct Arg {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual bool f34(Target*, void*, Value*);
};
__forceinline bool Lookup(Arg* arg, Target* target, void* ptr, Value* value) { return arg->f34(target, ptr, value); }
struct Object {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual Result* f5c();
    char pad[0x68]; Target target;
    void FUN_0097B5D0(Arg*);
};
// Looks up a value and forwards it to the target when found.
// FUNCTION: 0x0097B5D0
void Object::FUN_0097B5D0(Arg* arg) {
    Value value;
    value.type = 0;
    Result* result = f5c();
    Target* target = &result->target;
    Value* p = &value;
    if (Lookup(arg, target, (char*)*(void**)target + 0x11c, p))
        this->target.f3c(target, value.FUN_00983120(0));
    if (value.type >= 5) value.FUN_00983360();
}





