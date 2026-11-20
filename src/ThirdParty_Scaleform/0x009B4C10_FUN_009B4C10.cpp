struct Ref {
    int pad[2];
    struct VTable { void* first; void (__fastcall *release)(Ref*, int); } *vt;
};
struct SourceValue {
    void FUN_00939640(Ref**, int);
};
struct Source { int pad[30]; SourceValue* value; };
struct Target {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(SourceValue**, Ref*);
};
struct FUN_009B4C10_Class {
    int pad[4]; Target target;
    void FUN_009B4C10(Source* source);
};
// Passes a source value and its retrieved reference to the target.
// FUNCTION: 0x009B4C10
void FUN_009B4C10_Class::FUN_009B4C10(Source* source) {
    Ref* ref;
    source->value->FUN_00939640(&ref, 3);
    target.f3c(&source->value, ref);
    if (ref) ref->vt->release(ref, 0);
}
