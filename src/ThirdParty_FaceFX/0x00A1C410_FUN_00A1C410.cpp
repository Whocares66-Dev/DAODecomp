class FxArchiveStoreMemoryNoCopy {
public:
    int pad00;
    int unk04;
    int pad08;
    int unk0C;
    unsigned char vfunction2();
};

// FUNCTION: 0x00A1C410
unsigned char FxArchiveStoreMemoryNoCopy::vfunction2() {
    return unk0C != 0 && unk04 != 0;
}
