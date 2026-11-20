class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int base[3];
    GRefCountBaseImpl();
};
class GFxTextFilter : public GRefCountBaseImpl {
public:
    unsigned char unk10, unk11, unk12, unk13;
    unsigned char unk14, unk15, unk16, unk17;
    unsigned short unk18, unk1A, unk1C, unk1E;
    volatile int unk20;
    GFxTextFilter();
};
// Initializes the text filter defaults.
// FUNCTION: 0x009432D0
GFxTextFilter::GFxTextFilter() : unk10(0), unk11(0), unk12(0x10), unk13(0x80), unk14(0x40), unk15(0x40), unk16(0x10), unk17(0xff), unk18(0x1c2), unk1A(0x50), unk1C(0x39), unk1E(0x39), unk20(0) {}
