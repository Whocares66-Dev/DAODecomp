// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
// Scalar deleting destructor of FeslUnknown_0043C0D0 (vftable 0x00AE5720, base 0x00AE1C00).

struct FeslList0043A900 {
    void FUN_0043A900();
    __forceinline ~FeslList0043A900() { FUN_0043A900(); }
    int unk0;
    int unk4;
    int unk8;
};

struct FeslListInterface_00AE1C00 {
    virtual ~FeslListInterface_00AE1C00() {}
    virtual int vf04() = 0;
    virtual void* vf08(const char*) = 0;
    virtual void* vf0C(int) = 0;
    virtual void vf10(void*) = 0;
};

struct FeslUnknown_0043C0D0 : FeslListInterface_00AE1C00 {
    FeslUnknown_0043C0D0() {}
    virtual ~FeslUnknown_0043C0D0() {}
    virtual int vf04();
    virtual void* vf08(const char*);
    virtual void* vf0C(int);
    virtual void vf10(void*);
    FeslList0043A900 list;
};

// Destroys the owned list via FUN_0043A900, restores base vftable 0x00AE1C00, and frees if bit 0 is set.
// FUNCTION: 0x0043C0D0 FeslUnknown_0043C0D0::`scalar deleting destructor'
FeslUnknown_0043C0D0* Emit_0043C0D0() {
    return new FeslUnknown_0043C0D0;
}
