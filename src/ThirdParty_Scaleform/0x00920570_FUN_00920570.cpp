// Scaleform: GFxTextParagraphFormat constructor. Calls the GRefCountBaseImpl constructor, zeroes the
// paragraph-format fields at +0x10..+0x2A, then stores its vftable.

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl();
    int unk04[3];
};

class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
    GFxTextParagraphFormat();
    virtual ~GFxTextParagraphFormat();
    int unk10;
    short unk14;
    short unk16;
    short unk18;
    short unk1A;
    short unk1C;
    int unk20;
    int unk24;
    unsigned char unk28;
    short unk2A;
};

// FUNCTION: 0x00920570
GFxTextParagraphFormat::GFxTextParagraphFormat()
{
    unk10 = 0;
    unk14 = 0;
    unk16 = 0;
    unk18 = 0;
    unk1A = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2A = 0;
}
