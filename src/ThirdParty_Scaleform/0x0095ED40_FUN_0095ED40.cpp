template<class T, int PageShift>
struct GPodBVector {
    int pad0[3];
    T** pages;
};

typedef GPodBVector<unsigned char, 12> PageStore;

template<class T>
struct GFxCompactedFont {
    int pad0[4];
    T* store;
    int unk14;
    int unk18;
    int count;
    unsigned dataOffset;

    float FUN_0095ED40(unsigned first, unsigned second);
};

static __forceinline unsigned ReadPages(unsigned char** pages, unsigned offset)
{
    unsigned high = pages[(offset + 1) >> 12][(offset + 1) & 0xfff];
    unsigned low = pages[offset >> 12][offset & 0xfff];
    return (high << 8) | low;
}

static __forceinline unsigned ReadWord(PageStore* store, unsigned offset)
{
    return ReadPages(store->pages, offset);
}

// Searches six-byte records for a pair of character codes and returns the signed kerning adjustment.
// FUNCTION: 0x0095ED40
template<> float GFxCompactedFont<PageStore>::FUN_0095ED40(unsigned first, unsigned second)
{
    int high = count - 1;
    int low = 0;
    if (low <= high) {
        unsigned base = dataOffset;
        unsigned char** cachedPages = store->pages;
        while (low <= high) {
            int mid = (low + high) / 2;
            unsigned offset = base + mid * 6;
            unsigned key1 = ReadWord((PageStore* volatile&)store, offset);
            unsigned key2 = ReadPages(cachedPages, offset + 2);
            if (key1 == first && key2 == second) {
                PageStore* source = store;
                unsigned at = offset + 4;
                unsigned hi = source->pages[(at + 1) >> 12][(at + 1) & 0xfff];
                unsigned lo = source->pages[at >> 12][at & 0xfff];
                return (float)(short)((hi << 8) | lo);
            }

            bool less = first != key1 ? first < key1 : second < key2;
            if (less)
                high = mid - 1;
            else
                low = mid + 1;
        }
    }
    return 0.0f;
}
