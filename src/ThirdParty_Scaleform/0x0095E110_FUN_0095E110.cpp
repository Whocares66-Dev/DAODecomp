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

    __forceinline unsigned readSigned(unsigned offset, int* out) const {
        const signed char* cur = reinterpret_cast<const signed char*>(&(*buffer)[offset]);
        int low = *cur;
        if (!(low & 1)) {
            *out = low >> 1;
            return 1;
        }
        *out = (static_cast<signed char>((*buffer)[offset + 1]) << 7) | ((low >> 1) & 0x7f);
        return 2;
    }

    unsigned FUN_0095E070(unsigned offset, unsigned* value);
};

// The four shorts are unpacked by 0x0095F220 and converted by 0x0095F310.
struct FUN_0095F310_Data {
    FUN_0095E070_Data decoder;
    unsigned pos;
    short bounds[4];
    int moveX, moveY;
    unsigned pathsLeft, edgesLeft, edgePos;
    bool inlineEdges;
    void FUN_0095E110();
};

// Reads the start point and locates the edge data for the next glyph contour.
// FUNCTION: 0x0095E110
void FUN_0095F310_Data::FUN_0095E110() {
    if (pathsLeft) {
        pos += decoder.readSigned(pos, &moveX);
        pos += decoder.readSigned(pos, &moveY);

        pos += decoder.FUN_0095E070(pos, &edgesLeft);
        edgePos = pos;
        inlineEdges = true;
        if (edgesLeft & 1) {
            edgePos = edgesLeft >> 1;
            edgePos += decoder.FUN_0095E070(edgePos, &edgesLeft);
            inlineEdges = false;
        }
        edgesLeft >>= 1;
    }
}

