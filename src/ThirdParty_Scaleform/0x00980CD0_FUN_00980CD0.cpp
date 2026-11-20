struct Interface {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void f7(int, int, int);
};
struct Wrapper { Interface* object; int unk04; };
// Forwards arguments and the stored value to the wrapped object's virtual function.
// FUNCTION: 0x00980CD0
void __fastcall FUN_00980CD0(Wrapper* self, void*, int a, int b) {
    self->object->f7(a, self->unk04, b);
}
