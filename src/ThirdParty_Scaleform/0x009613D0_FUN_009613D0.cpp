template<class T> struct GPodVector {
    unsigned size, unk04;
    T* volatile data;
};

struct FUN_0095E070_Data {
    GPodVector<unsigned char>* volatile buffer;
    unsigned FUN_0095E070(unsigned, unsigned*);

    __forceinline unsigned char ByteAt(unsigned i) const {
        GPodVector<unsigned char>* b = const_cast<GPodVector<unsigned char>*&>(buffer);
        return const_cast<unsigned char*&>(b->data)[i];
    }
    __forceinline unsigned Read16(unsigned offset) {
        return ByteAt(offset) | (ByteAt(offset+1) << 8);
    }

    __forceinline unsigned Read32(unsigned offset) {
        unsigned char* p = buffer->data + offset;
        return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    }
};

struct GMemory {
    static void* __stdcall Alloc(unsigned);
    static void __stdcall Free(void*);
};

template<class T> struct GFxCompactedFont;

template<> struct GFxCompactedFont<GPodVector<unsigned char> > {
    char pad[16];
    FUN_0095E070_Data decoder;
    unsigned unk14, unk18, unk1C, unk20, unk24, unk28;
    unsigned char* unk2C;
    unsigned unk30, unk34;
    float unk38, unk3C, unk40;
    unsigned FUN_009613D0(unsigned);
};

__forceinline unsigned StringLength(GPodVector<unsigned char>* b, unsigned pos) {
    unsigned n = 0;
    if (const_cast<unsigned char*&>(b->data)[pos]) {
        const unsigned char* p = b->data + pos;
        do {
            ++p;
            ++n;
        } while (*p);
    }
    return n;
}

// Reads a font record and locates its associated data.
// FUNCTION: 0x009613D0
unsigned GFxCompactedFont<GPodVector<unsigned char> >::FUN_009613D0(unsigned pos) {
    GPodVector<unsigned char>* initial = decoder.buffer;
    if (initial->size < pos + 15)
        return 0;

    unsigned len = StringLength(initial, pos);
    ++len;
    unk24 = 0;
    if ((unsigned)len > unk28) {
        if (unk2C)
            GMemory::Free(unk2C);
        unk28 = len;
        unk2C = len ? (unsigned char*)GMemory::Alloc(len) : 0;
    }
    unk24 = len;
    for (unsigned i = 0; i < unk24; ++i)
        unk2C[i] = decoder.buffer->data[pos + i];

    unsigned n = pos + unk24;
    unk30 = decoder.Read16(n); n += 2;
    unk34 = decoder.Read16(n); n += 2;
    unk38 = (short)decoder.Read16(n); n += 2;
    unk3C = (short)decoder.Read16(n); n += 2;
    unk40 = (short)decoder.Read16(n); n += 2;
    unk14 = decoder.Read32(n); n += 4;
    n += decoder.Read32(n) + 4;
    unk18 = n;
    unsigned end = n + unk14 * 8;
    end += decoder.FUN_0095E070(end, &unk1C);
    unk20 = end;
    return end + unk1C * 6 - pos;
}
