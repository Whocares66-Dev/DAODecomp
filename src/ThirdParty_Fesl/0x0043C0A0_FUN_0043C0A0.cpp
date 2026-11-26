// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
// Scalar deleting destructor of FeslUnknown_0043C0A0 (vftable 0x00AE570C, base 0x00AE1C00).

struct FeslList0043A8C0 {
    void FUN_0043A8C0();
    __forceinline ~FeslList0043A8C0() { FUN_0043A8C0(); }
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

struct FeslUnknown_0043C0A0 : FeslListInterface_00AE1C00 {
    FeslUnknown_0043C0A0() {}
    virtual ~FeslUnknown_0043C0A0() {}
    virtual int vf04();
    virtual void* vf08(const char*);
    virtual void* vf0C(int);
    virtual void vf10(void*);
    FeslList0043A8C0 list;
};

// Destroys the owned list via FUN_0043A8C0, restores base vftable 0x00AE1C00, and frees if bit 0 is set.
// FUNCTION: 0x0043C0A0 FeslUnknown_0043C0A0::`scalar deleting destructor'
FeslUnknown_0043C0A0* Emit_0043C0A0() {
    return new FeslUnknown_0043C0A0;
}
