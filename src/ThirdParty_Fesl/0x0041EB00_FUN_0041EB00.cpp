struct Source {
    int unk0;
    int unk4;
    unsigned short unk8;
};

class FUN_0041EB00_owner {
public:
    char pad0[0x24];
    int unk24;
    unsigned short unk28;
    void Copy(const Source& source);
};

// FUNCTION: 0x0041EB00
void FUN_0041EB00_owner::Copy(const Source& source) {
    unk24 = source.unk4;
    unk28 = source.unk8;
}
