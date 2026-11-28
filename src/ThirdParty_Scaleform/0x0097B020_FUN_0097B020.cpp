static struct
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual char *f40();
    // Sets byte 0x9ca on the object returned by virtual slot 0x40.
    // FUNCTION: 0x0097B020
    void FUN_0097B020()
    {
        f40()[0x9ca] = 1;
    }
} object;
void force_emit()
{
    object.FUN_0097B020();
}
