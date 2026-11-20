#include <string.h>
namespace Fesl {
class FeslDateTime {
    int data[3];
public:
    FeslDateTime();
    FeslDateTime& operator=(const FeslDateTime&);
};
}
struct Fields { int a, b, c, d; };
struct Source {
    int a, b, c, d;
    char first[32];
    char second[32];
    Fesl::FeslDateTime date;
    int unk5c[3];
    int unk68;
};
__forceinline void copyString(char* dst, const char* src) { if (!src) *dst = 0; else strncpy(dst, src, 32); }
class FUN_00437470 {
    int a, b, c, d;
    Fesl::FeslDateTime date;
    int unk1c;
    char second[32], first[32];
public:
    FUN_00437470(const Source& source);
};
// Copies fields and strings from the source record.
// FUNCTION: 0x00437470
FUN_00437470::FUN_00437470(const Source& source) : a(0), b(0), c(0) {
    *(Fields*)&a = *(const Fields*)&source.a;
    date = source.date;
    unk1c = source.unk68;
    copyString(second, source.second);
    copyString(first, source.first);
}


