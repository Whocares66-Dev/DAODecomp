namespace DirtySDK {
extern int g_tagFieldSeparatorEnabled;
extern char g_tagFieldSeparator;
char* TagFieldReserve(char* record, int size, const char* name, int length);

// FUNCTION: 0x00444330
int TagFieldSetNumber(char* record, int size, const char* name, int number) {
    unsigned value = number;
    if (number < 10) {
        if (number < 0) {
            value = 0u - value;
        } else {
            char* out = TagFieldReserve(record, size, name, 1);
            if (!out) return -1;
            *out++ = (char)number + '0';
            if (g_tagFieldSeparatorEnabled && name) *out++ = g_tagFieldSeparator;
            *out = 0;
            return out - record;
        }
    }

    // Twelve bytes hold ten decimal digits, a minus sign, and the terminator.
    int buffer[3];
    char* end = reinterpret_cast<char*>(&buffer) + sizeof(buffer) - 1;
    char* p = end;
    *p = 0;
    do {
        *--p = (char)(value % 10) + '0';
        value /= 10;
    } while (value);
    if (number < 0) *--p = '-';

    char* out = TagFieldReserve(record, size, name, end - p);
    if (!out) return -1;
    while (*p) *out++ = *p++;
    if (g_tagFieldSeparatorEnabled && name) *out++ = g_tagFieldSeparator;
    *out = 0;
    return out - record;
}
}
