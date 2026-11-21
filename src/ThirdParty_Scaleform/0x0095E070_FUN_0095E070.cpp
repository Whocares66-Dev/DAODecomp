struct Buffer {
    int unk0;
    int unk4;
    unsigned char* unk8;

    __forceinline const unsigned char& operator[](unsigned index) const {
        return unk8[index];
    }
};

// Decodes a little-endian unsigned integer whose low two header bits encode its byte count.
// FUNCTION: 0x0095E070
int __fastcall FUN_0095E070(Buffer** self, void*, unsigned offset, unsigned* result) {
    const Buffer& bytes = **self;
    unsigned char first = bytes[offset];
    switch (first & 3) {
    case 0:
        *result = first >> 2;
        return 1;
    case 1:
        *result = (bytes[offset + 1] << 6) | (first >> 2);
        return 2;
    case 2: {
        unsigned upper = (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 3;
    }
    default: {
        unsigned upper = (bytes[offset + 3] << 16) | (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 4;
    }
    }
}
