namespace DirtySDK {
// FUNCTION: 0x0044B950
int ds_strnicmp(const char* a, const char* b, unsigned int count) {
    if (!count) return 0;
    unsigned int i = 0;
    int diff;
    char c1, c2;
    do {
        c1 = *a++;
        if ((unsigned char)(c1 - 'A') <= 25) c1 ^= 0x20;
        c2 = *b++;
        if ((unsigned char)(c2 - 'A') <= 25) c2 ^= 0x20;
        diff = c1 - c2;
        ++i;
    } while (c1 && !diff && i < count);
    return diff;
}
}
