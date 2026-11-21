#include <string.h>
struct UnnamedRecord {
    const char *unk0;
    const char *unk4;
    int unk8;
    bool FUN_00420780(const UnnamedRecord &other);
};
// Compares the strings and optional value of two records.
// FUNCTION: 0x00420780
bool UnnamedRecord::FUN_00420780(const UnnamedRecord &other) {
    if (strcmp(unk0, other.unk0) != 0) return false;
    if (unk8) return unk8 == other.unk8;
    return strcmp(unk4, other.unk4) == 0;
}

