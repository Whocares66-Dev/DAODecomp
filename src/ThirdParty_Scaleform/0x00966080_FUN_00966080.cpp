struct GFxSprite;
struct GFxSprite {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual bool v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(unsigned*, int);
    int unk4;
    struct { void (__fastcall *addRef)(GFxSprite*); void (__fastcall *release)(GFxSprite*, int); } *unk8;
    char padC[0x98];
    struct { void FUN_009DB070(unsigned*, int); } unkA4;
    void FUN_00966080(unsigned*, int);
};
// Holds a reference while forwarding an update to the sprite and its data.
// FUNCTION: 0x00966080
void GFxSprite::FUN_00966080(unsigned* a, int b) {
    if (this) unk8->addRef(this);
    if (!v3()) { unk8->release(this, 0); return; }
    unkA4.FUN_009DB070(a, b);
    v30(a, b);
    unk8->release(this, 0);
}

