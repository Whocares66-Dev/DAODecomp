struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool v4(int a);
};
struct Holder {
    char pad[0x10];
    Sub sub;
};
struct GASSuperObject {
    char pad[0x20];
    Holder* target;
    bool vfunction5(int a);
};

// FUNCTION: 0x00939CE0
bool GASSuperObject::vfunction5(int a)
{
    return target->sub.v4(a);
}
