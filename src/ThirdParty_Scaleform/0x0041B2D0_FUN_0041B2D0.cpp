class GDebugAllocator {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    void FUN_0041B2D0();
};
extern GDebugAllocator* DAT_00C1D99C;
GDebugAllocator* FUN_004191C0();

// Lazily initializes the allocator and forwards its virtual call.
// FUNCTION: 0x0041B2D0
void GDebugAllocator::FUN_0041B2D0() {
    if (!DAT_00C1D99C)
        DAT_00C1D99C = FUN_004191C0();
    DAT_00C1D99C->unk10();
}
