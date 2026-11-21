namespace DirtySDK {
extern unsigned char DAT_00AE5A40[], DAT_00AE5B40[];
extern int g_tagFieldSeparatorEnabled;
extern char g_tagFieldSeparator;
int TagFieldDelete(char* record, const char* name);
char* TagFieldReserve(char* record, int size, const char* name, int length);

static __forceinline int FinishField(char* record, const char* name, char* out, int left) {
    if (left < g_tagFieldSeparatorEnabled) {
        while (out != record) {
            --out;
            if (static_cast<unsigned char>(*out) < 32) {
                if (*out == '\n') ++out;
                *out = 0;
                return -1;
            }
        }
        *out = 0;
        return -1;
    }
    if (g_tagFieldSeparatorEnabled && name) *out++ = g_tagFieldSeparator;
    *out = 0;
    return out - record;
}

// FUNCTION: 0x00444830
int TagFieldSetString(char* record, int size, const char* name, const char* text) {
    const unsigned char* value = reinterpret_cast<const unsigned char*>(text);
    if (!value) {
        TagFieldDelete(record, name);
        return 0;
    }
    char* out = TagFieldReserve(record, size, name, 2);
    if (!out) return -1;
    int left = record + size - out - 1;
    const unsigned char* scan = value;
    while (*scan) {
        if (*scan == ' ' || *scan == ',') {
            *out++ = '"';
            left -= 2;
            break;
        }
        ++scan;
    }
    while (*value && left > 0) {
        if (DAT_00AE5A40[*value] & 1) {
            if (left >= 3) {
                *out++ = '%';
                *out++ = DAT_00AE5B40[*value >> 4];
                *out++ = DAT_00AE5B40[*value & 15];
            }
            left -= 3;
        } else {
            *out++ = *value;
            --left;
        }
        ++value;
    }
    if (*scan == ' ' || *scan == ',') *out++ = '"';
    return FinishField(record, name, out, left);
}
}

