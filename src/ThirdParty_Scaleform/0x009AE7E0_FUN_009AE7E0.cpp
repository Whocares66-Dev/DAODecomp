struct Blob44 { int d[11]; };

struct UnknownObject {
    void FUN_0094D8A0(const Blob44& source);
};

struct Holder {
    virtual void v0();
    UnknownObject** unk14;
};

struct Widget {
    int pad04[4];
    UnknownObject** unk14;
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual void Apply(const Blob44& b);
    bool FUN_009AE730();
    bool FUN_009AE7E0(const Blob44& b);
};

// Updates the wrapped object with b, then applies it if the check passes.
// FUNCTION: 0x009AE7E0
bool Widget::FUN_009AE7E0(const Blob44& b)
{
    if (*unk14 != 0)
        (*unk14)->FUN_0094D8A0(b);
    if (FUN_009AE730()) {
        Apply(b);
        return true;
    }
    return false;
}
