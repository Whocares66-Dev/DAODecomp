struct FUN_009DC060_Data {
    unsigned unk0, unk4, unk8;
    union { unsigned char unkC; struct { unsigned char kind : 3; }; };
    __forceinline unsigned GetKind() const { return unkC & 7; }
    void FUN_009DC060(const FUN_009DC060_Data* src);
};
// Copies fields selected by source flags, merging the nonzero low three flag bits.
// FUNCTION: 0x009DC060
void FUN_009DC060_Data::FUN_009DC060(const FUN_009DC060_Data* src)
{
    if (src->unkC & 7) { unsigned f = src->GetKind(); __assume(f & 7); kind = f & 7; }
    if (src->unkC & 8) { unsigned v = src->unk0; unkC |= 8; unk0 = v; }
    if (src->unkC & 16) { unsigned v = src->unk4; unkC |= 16; unk4 = v; }
    if (src->unkC & 32) { unsigned v = src->unk8; unkC |= 32; unk8 = v; }
}


