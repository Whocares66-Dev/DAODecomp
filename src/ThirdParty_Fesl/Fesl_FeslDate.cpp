#include <stdio.h>
#include <Fesl/FeslDate.h>

struct FUN_0041D9A0_Fields {
    int pad0;
    unsigned char unk4;
    unsigned char unk5;
    unsigned short unk6;
    FUN_0041D9A0_Fields& FUN_0041D9A0(const FUN_0041D9A0_Fields& other);
};

// Copies the fields at offsets 4 through 7.

// From src/ThirdParty_Fesl/0x0041D920_Fesl_FeslDate_ToString.cpp
// FUNCTION: 0x0041D920
int Fesl::FeslDate::ToString(char* buffer, unsigned int size)
{
    int m = month;
    return _snprintf(buffer, size, "%3s-%d-%d", FUN_0041D730(&m), (int)day, (int)year);
}

// From src/ThirdParty_Fesl/0x0041D9A0_FUN_0041D9A0.cpp
// FUNCTION: 0x0041D9A0
FUN_0041D9A0_Fields& FUN_0041D9A0_Fields::FUN_0041D9A0(const FUN_0041D9A0_Fields& other) {
    unk5 = other.unk5;
    unk4 = other.unk4;
    unk6 = other.unk6;
    return *this;
}
