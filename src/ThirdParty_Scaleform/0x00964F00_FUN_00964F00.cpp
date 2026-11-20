struct LookupData {
    int FUN_0094E080(int key);
};

struct Target {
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
};

struct GFxSprite {
    char pad0[0x24];
    Target* target;
    char pad1[0x9c - 0x28];
    LookupData* lookup;
    char pad2[0x1c8 - 0xa0];
    unsigned char flags;
    void vfunction22();
};

// Forwards to the target's virtual (slot 21) unless flags say otherwise.
// FUNCTION: 0x00964F00
void GFxSprite::vfunction22()
{
    Target* t = target;
    if (t) {
        unsigned char f = flags;
        if (!(f & 0x10) || !(f & 0x20)) {
            if (f & 4)
                lookup->FUN_0094E080(0);
            else
                t->v21();
        }
    }
}
