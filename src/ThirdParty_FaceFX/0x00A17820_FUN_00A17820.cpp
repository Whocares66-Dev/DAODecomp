// Candidate for 0x00A17820 FUN_00A17820. Check: python tools/daocheck.py <this file>

struct FxObject {
    void FUN_00A0F520(const char*, int, int);
    void vfunction4(void* p);
};

struct FxUseAllocator {
    void* FUN_00A17400(void* p);
};

struct FxObjectData {
    void FUN_00A175C0(void* p);
};

struct FxPhonemeMap {
    int unk0;
    FxUseAllocator fxUseAllocator;   // +0x4
    int unk8[2];                     // +0x8
    FxObjectData fxObjectData;       // +0x10
    void vfunction4(void* p);
};

// FUNCTION: 0x00A17820
void FxPhonemeMap::vfunction4(void* p)
{
    ((FxObject*)this)->vfunction4(p);
    ((FxObject*)p)->FUN_00A0F520("FxPhonemeMap", 0, 0);
    void* r = fxUseAllocator.FUN_00A17400(p);
    fxObjectData.FUN_00A175C0(r);
}
