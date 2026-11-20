namespace DirtySDK {
// FUNCTION: 0x0044B900
int ds_stricmp(const char* str1, const char* str2) {
    char c1;
    char c2;
    int diff;
    do {
        c1 = *str1++;
        if ((unsigned char)(c1 - 'A') <= 25)
            c1 ^= 0x20;
        c2 = *str2++;
        if ((unsigned char)(c2 - 'A') <= 25)
            c2 ^= 0x20;
        diff = c1 - c2;
    } while (c1 != 0 && diff == 0);
    return diff;
}
}
