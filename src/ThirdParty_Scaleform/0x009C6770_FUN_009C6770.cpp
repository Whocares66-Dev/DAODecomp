struct Object
{
    char pad[0x1d8];
    int unk1D8;
    int unk1DC;
};
struct Argument
{
    Object *object;
};
struct Interface
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30(Argument *, void *, void *, bool *);
};
struct Context
{
    int pad[4];
    Interface interface;
};
// Invokes the embedded interface for two adjacent fields.
// FUNCTION: 0x009C6770
void __fastcall FUN_009C6770(Context *self, void *, Argument *arg, char *data)
{
    bool flag = false;
    self->interface.f30(arg, &arg->object->unk1D8, data, &flag);
    bool flag2 = false;
    self->interface.f30(arg, &arg->object->unk1DC, data + 0x10, &flag2);
}
