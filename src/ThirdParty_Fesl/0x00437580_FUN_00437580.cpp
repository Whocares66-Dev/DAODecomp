#include <string.h>
#include <stdio.h>

struct FeslData {
    char pad0[0x18];
    char unk18[0x24];
    char unk3C[0x28];
    int unk64;
    char pad68[0xc];
    bool unk74;
    void FUN_00437580(int, char*);
};

// Splits and parses two strings and an integer from a semicolon-delimited value.
// FUNCTION: 0x00437580
void FeslData::FUN_00437580(int type, char* value) {
    if (type == 2 || type == 3) {
        char* p = strstr(value, ";");
        *p = 0;
        sscanf(value, "%32s", unk3C);
        char* q = strstr(p + 1, ";");
        *q = 0;
        sscanf(p + 1, "%32s", unk18);
        sscanf(q + 1, "%d", &unk64);
        unk74 = true;
    }
}
