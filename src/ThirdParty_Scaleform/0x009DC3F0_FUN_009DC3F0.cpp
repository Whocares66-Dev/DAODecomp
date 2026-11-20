struct Stub9DBE60 {
    int unk0;
    unsigned unk4;
    unsigned unk8;
    bool Check() const;
    void FUN_009DC2F0();
    void FUN_009DC3F0(unsigned amount);
};
__declspec(noinline) bool Stub9DBE60::Check() const { return unk4 >= unk8; }
// Advances the offset if the stream is not at its limit.
// FUNCTION: 0x009DC3F0
void Stub9DBE60::FUN_009DC3F0(unsigned amount) {
    if (!Check() && amount > 0) {
        unk4 += amount;
        FUN_009DC2F0();
    }
}
