struct Outer { char pad[0x6c]; };

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual int GetType();
    Outer* ToOuter();
};

// Returns the enclosing object (this - 0x6c) when GetType() is 2, else null.
// FUNCTION: 0x0099ADB0
Outer* Inner::ToOuter()
{
    if (GetType() == 2)
        return (Outer*)((char*)this - 0x6c);
    return 0;
}
