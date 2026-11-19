// Candidate for 0x007977B0 Equipment::GetSetCount.

class Equipment {
public:
    int pad0[18];   // 0x00..0x47
    int unk48;      // +0x48
    int unk4C;      // +0x4C
    int GetSetCount();
};

// FUNCTION: 0x007977B0
int Equipment::GetSetCount() {
    if (unk48 == 0) {
        return 0;
    }
    return (unk4C - unk48) >> 5;
}
