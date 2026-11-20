// best attempt, score 27 (0 = match), Claude Sonnet (subscription): score 27: same size, only difference is scheduling of 'mov ebx,[esi+0xc]; test ebx,ebx' (original +0x1b after the dx load, ours hoisted to +0x4 before edi load). Tried: old local placed at every position between/after the field copies, local copies of unk10/unk14, if(old=...) form, __forceinline Clear() helper, void*/unsigned short member types: scheduler always hoists the load. Else-branch zero matched via unkC = mem ? Init(...) : 0. Layout: +4 u16, +8 int, +0xC ptr to 0x28-byte FUN_009CF450 (freed via FUN_009CEB60 + GMemory::Free), +0x10 u16, +0x14 float. Suspect source differs in how unkC is read (maybe inlined from another function).
struct GMemory {
    static void* __stdcall Alloc(unsigned int size);
    static void __stdcall Free(void* ptr);
};
struct Data;
void __fastcall FUN_009CEB60(Data *p);
struct GMatrix2D { void SetIdentity(); };
struct FUN_009CF450 {
    unsigned char unk0;
    unsigned char pad1[7];
    int unk8;
    int unkC;
    GMatrix2D matrix;
    FUN_009CF450* Init(unsigned char*);
};
struct FUN_009CFA20 {
    int unk0;
    short unk4;
    int unk8;
    FUN_009CF450* unkC;
    volatile short unk10;
    short pad12;
    float unk14;
    FUN_009CFA20* Assign(FUN_009CFA20* o);
};
// Copies the fields from another record, recreating the owned sub-record.
// FUNCTION: 0x009CFA20
FUN_009CFA20* FUN_009CFA20::Assign(FUN_009CFA20* o)
{
    unk4 = o->unk4;
    unk8 = o->unk8;
    unk10 = o->unk10;
    FUN_009CF450* old = unkC;
    unk14 = o->unk14;
    if (old) {
        FUN_009CEB60((Data*)old);
        GMemory::Free(old);
        unkC = 0;
    }
    if (o->unkC) {
        void* mem = GMemory::Alloc(0x28);
        unkC = mem ? ((FUN_009CF450*)mem)->Init((unsigned char*)o->unkC) : 0;
    }
    return this;
}

