int __stdcall FUN_0090F000(const char* left, const char* right);

struct GStringData {
    int unk0;
    int unk4;
    long refs;
    char text[1];
};

struct GString {
    GStringData* data;
};

__forceinline int compareNames(const GString& left, GStringData* right)
{
    return FUN_0090F000(left.data->text, right->text);
}

struct GRefCountBaseImpl {
    virtual ~GRefCountBaseImpl() throw();
    int pad04[3];
};

struct GFxTextFormat : GRefCountBaseImpl {
    GString unk10;
    GString unk14;
    int unk18;
    int unk1C;
    unsigned unk20;
    unsigned short unk24;
    unsigned short unk26;
    unsigned char flag0 : 1;
    unsigned char flag1 : 1;
    unsigned short unk2A;

    __forceinline bool hasName() const { return (unsigned char)(unk2A >> 2) & 1; }
    __forceinline bool hasHandle() const { return (unsigned short)(unk2A >> 11) & 1; }
    int FUN_009A04B0(const GFxTextFormat& other) const;
};

// Compares the names case-insensitively or matches the handles, then compares both format flags.
// FUNCTION: 0x009A04B0
int GFxTextFormat::FUN_009A04B0(const GFxTextFormat& other) const
{
    if (!hasName() || !other.hasName() || compareNames(unk10, other.unk10.data)) {
        if (!hasHandle() || !other.hasHandle() || unk1C != other.unk1C)
            return 0;
    }
    if (flag0 != other.flag0 || flag1 != other.flag1)
        return 0;
    return 1;
}
