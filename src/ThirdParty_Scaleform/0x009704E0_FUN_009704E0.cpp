// Propagates the "hidden/flag bit 0" state to all children, then notifies each child (vslot 15).
struct GFxChar {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int v14();
    virtual void v15();
    char pad[0x6a - 4];
    unsigned char flags6a;
    char pad2[0xa0 - 0x6b];
    GFxChar** children;
    unsigned int childCount;
    __forceinline void SetBit(bool v) {
        if (v) flags6a |= 1;
        else flags6a &= 0xfe;
    }
    void FUN_009704E0();
};

// FUNCTION: 0x009704E0
void GFxChar::FUN_009704E0()
{
    bool b = v14() != 0;
    if ((flags6a & 1) || !b) {
        for (unsigned int i = 0; i < childCount; i++) {
            GFxChar* c = children[i];
            if (c) {
                c->SetBit((flags6a & 1) || b);
                c->v15();
            }
        }
    }
}
