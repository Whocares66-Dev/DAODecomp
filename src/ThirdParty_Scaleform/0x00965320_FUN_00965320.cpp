class GFxSprite {
public:    virtual void v0();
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
    virtual void v22();
    virtual int v23();
    char pad4[0x1c4];
    unsigned char unk1C8;
    void FUN_00943160(int);
    bool FUN_00965320(GFxSprite*);
};
// Checks a flag and forwards a virtual result to the supplied object.
// FUNCTION: 0x00965320
bool GFxSprite::FUN_00965320(GFxSprite* p) {
    if (!(unk1C8 & 4)) {
    p->FUN_00943160(v23());
    return true;
    }
    return false;
}

