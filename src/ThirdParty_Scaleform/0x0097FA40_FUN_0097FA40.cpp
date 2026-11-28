namespace GMemory
{
void __stdcall Free(void *);
}
struct CopyTarget;
struct FUN_0097B320_t
{
    int count;
    void *owner;
    void ReleasePair();
};
struct Part88
{
    void FUN_0097F8D0(const Part88 &);
};
struct Block
{
    int v[8];
};
struct FUN_0097C210_Class
{
    virtual void v0();
    virtual void v1();
    char pad04[0x14];
    int unk18;
    char pad1c[0xc];
    Block unk28;
    float unk48, unk4c, unk50, unk54, unk58, unk5c;
    char pad60[0x18];
    FUN_0097B320_t *unk78;
    char pad7c[8];
    CopyTarget *unk84;
    Part88 unk88;
    void FUN_0097C210(const CopyTarget &);
    void FUN_0097FA40(FUN_0097C210_Class &);
};
// Copies state and transfers the referenced object from the source.
// FUNCTION: 0x0097FA40
void FUN_0097C210_Class::FUN_0097FA40(FUN_0097C210_Class &other)
{
    unk18 = other.unk18;
    unk28 = other.unk28;
    v1();
    unk48 = other.unk48;
    unk4c = other.unk4c;
    unk50 = other.unk50;
    unk54 = other.unk54;
    unk58 = other.unk58;
    unk5c = other.unk5c;
    unk88.FUN_0097F8D0(other.unk88);
    if (other.unk84)
        FUN_0097C210(*other.unk84);
    if (other.unk78)
        ++other.unk78->count;
    FUN_0097B320_t *p = unk78;
    if (p && --p->count <= 0)
    {
        p->ReleasePair();
        GMemory::Free(p);
    }
    unk78 = other.unk78;
    p = other.unk78;
    if (p && --p->count <= 0)
    {
        p->ReleasePair();
        GMemory::Free(p);
    }
    other.unk78 = 0;
    if (unk78)
        unk78->owner = this;
}
