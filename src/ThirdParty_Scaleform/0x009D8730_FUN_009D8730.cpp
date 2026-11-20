class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};
class Stub { public: int value; void SetDword_0x0(unsigned int) throw(); };
class GFxFontCompactor : public GRefCountBaseImpl {
public:
    GFxFontCompactor(unsigned int);
    virtual ~GFxFontCompactor() throw();
    Stub unk10, unk14;
    volatile int unk18, unk1C, unk20, unk24, unk28, unk2C, unk30;
    volatile int unk34, unk38, unk3C, unk40, unk44;
    volatile int unk48, unk4C, unk50, unk54, unk58;
    volatile int unk5C, unk60, unk64, unk68, unk6C, unk70;
    volatile int unk74, unk78, unk7C, unk80, unk84;
};
// Initializes the font compactor's storage and allocation settings.
// FUNCTION: 0x009D8730
GFxFontCompactor::GFxFontCompactor(unsigned int value) {
    unk10.SetDword_0x0(value);
    unk14.SetDword_0x0(value);
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 64;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 64;
    unk48 = 0;
    unk4C = 0;
    unk50 = 0;
    unk54 = 0;
    unk58 = 64;
    unk5C = 0;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk6C = 0;
    unk70 = 64;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 64;
}



