struct ChunkedData {
    int pad0[3];
    unsigned char** pages;
};

struct Decoder {
    int pad0[4];
    ChunkedData* data;
    int pad14;
    int offset;

    float FUN_0095ECE0(int index);
};

// Reads a signed 16-bit value from paged data and converts it to an unsigned float.
// FUNCTION: 0x0095ECE0
float Decoder::FUN_0095ECE0(int index) {
    unsigned int pos = offset + index * 8 + 2;
    unsigned int next = pos + 1;
    unsigned char** pages = data->pages;

    unsigned char high = pages[next >> 12][next & 0xfff];
    unsigned char low = pages[pos >> 12][pos & 0xfff];
    short value = (short)((high << 8) | low);
    unsigned int unsignedValue = (unsigned int)(int)value;
    return (float)unsignedValue;
}
