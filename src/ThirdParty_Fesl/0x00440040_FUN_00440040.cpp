// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
// Scalar deleting destructor of FeslUnknown_00440040 (vftable 0x00AE5760, base
// 0x00AE1C00).

struct FeslList0043F110
{
    void FUN_0043F110();
    __forceinline ~FeslList0043F110()
    {
        FUN_0043F110();
    }
    int unk0;
    int unk4;
    int unk8;
};

struct FeslListInterface_00AE1C00
{
    virtual ~FeslListInterface_00AE1C00()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(const char *) = 0;
    virtual void *vf0C(int) = 0;
    virtual void vf10(void *) = 0;
};

struct FeslUnknown_00440040 : FeslListInterface_00AE1C00
{
    FeslUnknown_00440040()
    {
    }
    virtual ~FeslUnknown_00440040()
    {
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    FeslList0043F110 list;
};

// Destroys the owned list via FUN_0043F110, restores base vftable 0x00AE1C00,
// and frees if bit 0 is set.
// FUNCTION: 0x00440040 FeslUnknown_00440040::`scalar deleting destructor'
FeslUnknown_00440040 *Emit_00440040()
{
    return new FeslUnknown_00440040;
}
