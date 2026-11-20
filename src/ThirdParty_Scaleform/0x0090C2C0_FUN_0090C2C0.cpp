// Calls virtual slot 0 to get an object, then calls its slot 2 (tail call) if non-null.
struct GRefTarget {
    virtual void v0();
    virtual void v1();
    virtual void v2(int a, int b);
};

struct GFxSharedState {
    virtual GRefTarget* GetTarget();

    // FUNCTION: 0x0090C2C0
    void FUN_0090C2C0(int a, int b);
};

void GFxSharedState::FUN_0090C2C0(int a, int b)
{
    GRefTarget* p = GetTarget();
    if (p)
        p->v2(a, b);
}
