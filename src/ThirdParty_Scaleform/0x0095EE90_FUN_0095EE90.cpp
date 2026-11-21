template<class T>
struct GPodVector {
    unsigned size;
    unsigned unk04;
    T* data;

    __forceinline const T& operator[](unsigned index) const {
        return data[index];
    }
};

template<class Buffer>
struct GFxCompactedFont {
    int pad0[4];
    const Buffer* buffer;
    int count;
    unsigned tableOffset;

    int FUN_0095EE90(unsigned short key) const;
};

// Finds the glyph index by binary-searching eight-byte records for the character code.
// FUNCTION: 0x0095EE90
template<> int GFxCompactedFont<GPodVector<unsigned char> >::FUN_0095EE90(unsigned short key) const
{
    int high = count - 1;
    int low = 0;
    if (high >= 0) {
        unsigned table = tableOffset;
        do {
            int mid = (high + low) / 2;
            unsigned offset = table + mid * 8;
            unsigned value = ((*buffer)[offset + 1] << 8) | (*buffer)[offset];
            if (key == value)
                return mid;
            if (key < value)
                high = mid - 1;
            else
                low = mid + 1;
        } while (low <= high);
    }
    return -1;
}
