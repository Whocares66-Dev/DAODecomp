extern unsigned int DAT_00B4C0E4[];
// Advances past a compactly encoded collection.
// FUNCTION: 0x00946CF0
void __fastcall FUN_00946CF0(unsigned char** object) {
    unsigned char* p = object[1];
    unsigned char header = *p;
    unsigned bits = header;
    unsigned mask = 1;
    unsigned count;
    unsigned short* small = 0;
    unsigned int* large = 0;
    if (header & 1) {
        count = ((header >> 1) & 3) + 1;
        bits = (header >> 3) & 15;
        small = (unsigned short*)(((unsigned)(p + 5) & ~1u) + 4);
    } else {
        unsigned width = (header & 8) ? 4 : 2;
        unsigned char align = (header >> 1) & 3;
        if (!align) { object[1] = p + 1; return; }
        p = (unsigned char*)(((((unsigned)(p + align) & ~(align - 1)) + width + DAT_00B4C0E4[align] * 3 - 1)) & ~(width - 1));
        count = header >> 4;
        if (width == 2) {
            small = (unsigned short*)p;
            if (!count) count = *small++;
            small += 2;
            bits = *small++;
        } else {
            large = (unsigned int*)p;
            if (!count) count = *large++;
            large += 2;
            bits = *large++;
        }
    }
    if (small) {
        for (unsigned i = count; i > 0; --i) {
            if (mask > 0x8000) { bits = (short)*small++; mask = 1; }
            if (bits & mask) small += 4; else small += 2;
            mask <<= 1;
        }
        object[1] = (unsigned char*)small;
    } else {
        
        for (unsigned i = count; i > 0; --i) {
            if (!mask) { bits = (short)*small++; mask = 1; }
            if (bits & mask) large += 4; else large += 2;
            mask <<= 1;
        }
        object[1] = (unsigned char*)large;
    }
}
