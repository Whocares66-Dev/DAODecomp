class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl();
    int unk04[3];
};

class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
    GFxTextParagraphFormat(const GFxTextParagraphFormat& other);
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
    void FUN_009A06C0(int* p) throw();
};

// FUNCTION: 0x00985CC0
GFxTextParagraphFormat::GFxTextParagraphFormat(const GFxTextParagraphFormat& other)
    : unk10(0), unk14(other.unk14), unk16(other.unk16), unk18(other.unk18),
      unk1A(other.unk1A), unk1C(other.unk1C), unk20(other.unk20),
      unk24(other.unk24), unk28(other.unk28), unk2A(other.unk2A)
{
    FUN_009A06C0((int*)*(int*)((char*)&other + 0x10));
}
