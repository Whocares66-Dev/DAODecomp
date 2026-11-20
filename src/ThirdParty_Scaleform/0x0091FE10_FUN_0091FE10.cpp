struct Result {
    char pad0[0x9ca];
    bool unk9CA;
};
struct Interface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
    virtual Result* f40();
};
// Sets a flag on the object returned by virtual slot 0x40, if present.
// FUNCTION: 0x0091FE10
void __fastcall FUN_0091FE10(Interface* p) {
    Result* result = p->f40();
    if (result) result->unk9CA = true;
}
