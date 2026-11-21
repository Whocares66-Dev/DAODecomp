#include "GRefCountBaseImpl.h"

template<class T>
struct GPodVector {
    unsigned size, capacity;
    T* data;

    __forceinline const T& operator[](unsigned i) const { return data[i]; }
};

template<class Buffer>
struct FUN_0095E070_Data {
    const Buffer* buffer;

    __forceinline unsigned Read32(unsigned offset) const {
        unsigned value = unsigned((*buffer)[offset + 3]) << 24;
        value |= unsigned((*buffer)[offset + 2]) << 16;
        value |= unsigned((*buffer)[offset + 1]) << 8;
        value |= (*buffer)[offset];
        return value;
    }
};

struct FUN_0095F310_Data {
    void FUN_0095F370(int start);
};

template<class Buffer>
struct GFxCompactedFont : GRefCountBaseImpl {
    FUN_0095E070_Data<Buffer> decoder;
    unsigned glyphCount;
    unsigned glyphTableOffset;

    void FUN_00960BD0(unsigned index, FUN_0095F310_Data* reader) const;
};

// Reads the glyph's little-endian offset and initializes its contour decoder.
// FUNCTION: 0x00960BD0
template<> void GFxCompactedFont<GPodVector<unsigned char> >::FUN_00960BD0(unsigned index, FUN_0095F310_Data* reader) const {
    reader->FUN_0095F370(decoder.Read32(glyphTableOffset + index * 8 + 4));
}
