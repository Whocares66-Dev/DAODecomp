// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
// Scalar deleting destructor of FeslUnknown_0043A010 (vftable 0x00AE56FC, base 0x00AE5558).

struct FeslTree00438600 {
    int unk0;
    int unk4;
    int unk8;
    void* root;
    void FUN_00438600(void* node);
    __forceinline ~FeslTree00438600() { FUN_00438600(root); }
};

struct FeslBase_00AE5558 {
    virtual ~FeslBase_00AE5558() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C();
};

struct FeslUnknown_0043A010 : FeslBase_00AE5558 {
    FeslUnknown_0043A010() {}
    virtual ~FeslUnknown_0043A010() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    FeslTree00438600 tree;
};

// Destroys the owned tree via FUN_00438600(root), restores base vftable 0x00AE5558, and frees if bit 0 is set.
// FUNCTION: 0x0043A010 FeslUnknown_0043A010::`scalar deleting destructor'
FeslUnknown_0043A010* Emit_0043A010() {
    return new FeslUnknown_0043A010;
}
