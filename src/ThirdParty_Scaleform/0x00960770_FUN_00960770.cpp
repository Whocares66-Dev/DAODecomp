class Reader { public: unsigned GetByte(unsigned index) const; };
class PagedByteReader {
public:
    unsigned unk0;
    unsigned unk4;
    short unk8, unkA, unkC, unkE;
    int unk10[6];
    void SetDword_0x0(unsigned);
    void FUN_0095F1A0(unsigned);
};
typedef struct {
public:
    char pad0[16];
    Reader reader;
    unsigned unk14;
    unsigned unk18;
    float FUN_00960770(int index);
} UnknownContext;
// Calculates the vertical extent of a decoded record.
// FUNCTION: 0x00960770
float UnknownContext::FUN_00960770(int index) {
    PagedByteReader local;
    local.SetDword_0x0(*(unsigned*)&reader);
    local.FUN_0095F1A0(reader.GetByte(unk18 + 4 + index * 8));
    if (local.unk8 < local.unkC) {
        if (local.unkA < local.unkE) goto done;
    }
    local.unkA = local.unkE = 0;
 done:
    return (float)(local.unkE - local.unkA);
}


