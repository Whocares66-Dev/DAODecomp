#pragma once
namespace Fesl
{
// The assignment at 0x004311F0 copies three bounded strings and the final byte.
// Every embedding (handlers 7, 8 and 10 in 0x00432E20, 0x00432A00, 0x00432150, 0x004321C0) constructs it inline
// as type 2 with empty strings.
struct FeslUnknown_004311F0
{
    __forceinline FeslUnknown_004311F0() : type(2)
    {
        text04[0] = 0;
        text84[0] = 0;
        textA4[0] = 0;
        unk4A4 = 0;
    }
    FeslUnknown_004311F0(const char *a, const char *b, const char *c, char flag); // 0x004320C0
    FeslUnknown_004311F0 &operator=(const FeslUnknown_004311F0 &);                // 0x004311F0
    int type;
    char text04[0x80];
    char text84[0x20];
    char textA4[0x400];
    char unk4A4;
};
} // namespace Fesl
