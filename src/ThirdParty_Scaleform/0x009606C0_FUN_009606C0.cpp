struct PageTable {
    int pad0[3];
    unsigned char** pages;
};

struct Reader {
    PageTable* object;
    unsigned GetByte(unsigned index) const;
};

class PagedByteReader
{
public:
    PagedByteReader(PageTable* p);
    void FUN_0095F1A0(unsigned idx);

    PageTable* obj;
    unsigned unk04;
    short unk08, unk0A, unk0C, unk0E;
    int pad10[6];
};

struct HorizontalBounds {
    short left, right;
};

template<class T, int N> class GPodBVector;

// This is the font member at GFxFontDataCompactedSwf + 0x38.
template<class T> struct GFxCompactedFont {
    char pad0[0x10];
    Reader reader;
    unsigned unk14;
    unsigned unk18;

    __forceinline HorizontalBounds ReadHorizontalBounds(unsigned idx) {
        HorizontalBounds bounds;
        PagedByteReader decoder(reader.object);
        unsigned entry = unk18 + idx * 8;
        decoder.FUN_0095F1A0(reader.GetByte(entry + 4));

        bounds.left = decoder.unk08;
        bounds.right = decoder.unk0C;
        if (bounds.left >= bounds.right || decoder.unk0A >= decoder.unk0E) {
            unsigned char** pages = reader.object->pages;
            unsigned offset = entry + 2;
            bounds.left = 0;
            unsigned short width = (unsigned short)(
                pages[(offset + 1) >> 12][(offset + 1) & 0xfff] << 8);
            width |= pages[offset >> 12][offset & 0xfff];
            bounds.right = (short)width;
        }
        return bounds;
    }

    float FUN_009606C0(unsigned idx);
};

// Returns the width of the rectangle for entry idx.
// FUNCTION: 0x009606C0
template<> float GFxCompactedFont<GPodBVector<unsigned char, 12> >::FUN_009606C0(unsigned idx)
{
    HorizontalBounds bounds = ReadHorizontalBounds(idx);
    return (float)(bounds.right - bounds.left);
}
