namespace Items {
// FUNCTION: 0x00A66490
unsigned int __cdecl MaskToSlot(unsigned int mask) {
    unsigned int i = 0;
    do {
        if (mask & (1u << i)) {
            return i;
        }
        ++i;
    } while (i < 0x14);
    return 0xff;
}
}
