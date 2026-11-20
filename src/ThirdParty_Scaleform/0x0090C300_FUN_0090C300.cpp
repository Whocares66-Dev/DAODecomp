// Calls virtual slot 0 to get a target object, then forwards its three arguments to the target's slot 4.
struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a, int b, int c);
};

struct Source {
    virtual Target* GetTarget();
    void Forward(int a, int b, int c);
};

// FUNCTION: 0x0090C300
void Source::Forward(int a, int b, int c)
{
    Target* t = GetTarget();
    if (t)
        t->v4(a, b, c);
}
