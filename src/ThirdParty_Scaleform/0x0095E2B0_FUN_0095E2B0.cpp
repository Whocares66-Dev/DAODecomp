extern const unsigned char DAT_00B4CC8C[];

struct FUN_0095E070_Data {
    struct ByteArray {
        unsigned unk0, unk4;
        const unsigned char* unk8;
        __forceinline const unsigned char& operator[](unsigned pos) const {
            return unk8[pos];
        }
    };
    const ByteArray* buffer;
    unsigned FUN_0095E2B0(unsigned pos, unsigned char* out) const;
};

// Copies one packed glyph edge and returns its byte length.
// FUNCTION: 0x0095E2B0
unsigned FUN_0095E070_Data::FUN_0095E2B0(unsigned pos, unsigned char* out) const {
    unsigned char* begin = out;
    *begin++ = (*buffer)[pos];
    unsigned count = DAT_00B4CC8C[begin[-1] & 15];
    ++pos;
    ++out;
    for (unsigned i = 0; i < count; ++i) {
        *out++ = (*buffer)[pos++];
    }
    return count + 1;
}
