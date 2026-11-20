struct Sub {
    virtual void v0(void* p);
    virtual void v1(void* p);
};

struct Holder {
    char pad[0x10];
    Sub sub;
    void* FUN_00918320(void* p);
};

// Forwards the argument to virtual slot 1 of the embedded object at +0x10 and returns it.
// FUNCTION: 0x00918320
void* Holder::FUN_00918320(void* p)
{
    sub.v1(p);
    return p;
}
