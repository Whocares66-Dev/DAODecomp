struct GString {
    int* p;
    GString() throw();
    ~GString() throw();
};

__forceinline const GString& Empty()
{
    static GString value;
    return value;
}

class GFxTextFormat {
public:
    char pad0[0x10];
    GString unk10;
    char pad14[0x16];
    unsigned short unk2A;
    const GString& FUN_009A0850() const;
};

// Returns the format's string at +0x10, or a shared empty string when absent.
// FUNCTION: 0x009A0850
const GString& GFxTextFormat::FUN_009A0850() const
{
    const GString& empty = Empty();
    if ((unsigned char)(unk2A >> 2) & 1)
        return unk10;
    return empty;
}
