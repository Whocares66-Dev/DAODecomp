namespace DirtySDK {
extern unsigned char DAT_00AE5C50[];
// FUNCTION: 0x004441A0
unsigned char* TagFieldFind(unsigned char* record, unsigned char* nameArg) {
    unsigned char* name = nameArg;
    unsigned char diff = 0;
    if (!record || !name || !*name) return 0;
    unsigned char* p = name;
    do {
        if (!*record) return 0;
        diff |= DAT_00AE5C50[*p++] ^ DAT_00AE5C50[*record++];
    } while (*p);
    int len = p - name;
    if (!diff && *record == '=') return record + 1;
    if (*record) {
        ++record;
        while (*record) {
            if (*record == '=') {
                if (record[-1] <= ' ') return 0;
                unsigned char* start = record - len;
                unsigned char* q = start;
                if (start[-1] <= ' ') {
                    if (DAT_00AE5C50[*q] == DAT_00AE5C50[name[q-start]]) {
                        do { ++q; } while (DAT_00AE5C50[*q] == DAT_00AE5C50[name[q-start]]);
                    }
                    if (q == record) return record + 1;
                }
            }
            ++record;
        }
    }
    return 0;
}
}

