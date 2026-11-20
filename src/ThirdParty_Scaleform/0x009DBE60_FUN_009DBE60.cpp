// Candidate for 0x009DBE60 FUN_009DBE60. Check: python tools/daocheck.py <this file>

struct Stub9DBE60 {
    int unk0;
    unsigned unk4;
    unsigned unk8;
    bool Check() const;
};

// FUNCTION: 0x009DBE60
bool Stub9DBE60::Check() const {
    return unk4 >= unk8;
}
