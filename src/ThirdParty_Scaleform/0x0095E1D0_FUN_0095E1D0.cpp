struct PageTable { int pad[3]; unsigned char** pages; };
struct Decoder {
    PageTable* table;
    int decode(unsigned value, unsigned* out);
};
// Returns the number of bytes consumed while decoding one packed value.
// FUNCTION: 0x0095E1D0
int Decoder::decode(unsigned value, unsigned* out) {
    unsigned first = table->pages[value >> 12][value & 0xfff];
    if ((first & 1) == 0) {
        *out = first >> 1;
        return 1;
    }
    unsigned second = table->pages[(value + 1) >> 12][(value + 1) & 0xfff];
    *out = (second << 7) | (first >> 1);
    return 2;
}

