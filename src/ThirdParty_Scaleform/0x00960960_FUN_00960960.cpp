template<class T, int PageShift> struct GPodBVector {
    int pad0[3];
    T** pages;
};

typedef GPodBVector<unsigned char, 12> PageTable;

struct Reader {
    PageTable* object;
    unsigned GetByte(unsigned index) const;
};

struct PagedByteReader {
    PageTable* object;
    unsigned pos;
    short xMin, yMin, xMax, yMax;
    int pad10[6];

    PagedByteReader(PageTable* object);
    void FUN_0095F1A0(unsigned pos);
    void Convert(float* out);
};

template<class T> struct GFxCompactedFont {
    int pad0[4];
    Reader reader;
    unsigned glyphCount;
    unsigned glyphTableOffset;

    void FUN_00960960(unsigned index, float* out);
};

// Converts glyph bounds to floats, using the stored advance for an empty glyph rectangle.
// FUNCTION: 0x00960960
template<> void GFxCompactedFont<PageTable>::FUN_00960960(unsigned index, float* out) {
    PagedByteReader bounds(reader.object);
    unsigned entry = glyphTableOffset + index * 8;
    bounds.FUN_0095F1A0(reader.GetByte(entry + 4));
    if (bounds.xMin >= bounds.xMax || bounds.yMin >= bounds.yMax) {
        unsigned lowOffset = entry + 2;
        unsigned highOffset = lowOffset + 1;
        bounds.yMax = 0;
        bounds.yMin = 0;
        bounds.xMin = 0;
        unsigned char** pages = reader.object->pages;
        bounds.xMax = (pages[highOffset >> 12][highOffset & 0xfff] << 8)
                    | pages[lowOffset >> 12][lowOffset & 0xfff];
    }
    bounds.Convert(out);
}
