struct Interface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(void*);
};
struct Object {
    char pad[0x504];
    Interface* unk504;
    void FUN_0041ABA0(char* arg);
};
// Forwards an adjusted pointer to the object's interface.
// FUNCTION: 0x0041ABA0
void Object::FUN_0041ABA0(char* arg) {
    unk504->f6(arg - 4);
}
