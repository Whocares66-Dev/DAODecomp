template<class T>
struct GPodVector {
    unsigned size;
    unsigned unk04;
    T* data;

    __forceinline const T& operator[](unsigned index) const {
        return data[index];
    }
};

// The caller at 0x009613D0 also uses this decoder at +0x10 in its font.
struct FUN_0095E070_Data {
    const GPodVector<unsigned char>* buffer;

    __forceinline unsigned readUnsigned(unsigned offset, unsigned* out) const {
        unsigned low = (*buffer)[offset];
        if (!(low & 1)) {
            *out = low >> 1;
            return 1;
        }
        *out = ((*buffer)[offset + 1] << 7) | (low >> 1);
        return 2;
    }
};

// The four shorts are unpacked by 0x0095F220 and converted by 0x0095F310.
struct FUN_0095F310_Data {
    FUN_0095E070_Data decoder;
    unsigned pos;
    short bounds[4];
    int moveX, moveY;
    unsigned pathsLeft;
    void FUN_0095E110();
    void FUN_0095F220(int);
    void FUN_0095F370(int);
};

// Reads the glyph bounds and contour count, then initializes the first contour.
// FUNCTION: 0x0095F370
void FUN_0095F310_Data::FUN_0095F370(int start) {
    FUN_0095F220(start);
    pos += decoder.readUnsigned(pos, &pathsLeft);
    FUN_0095E110();
}
