#pragma once
namespace Fesl
{
// The assignment at 0x004311F0 copies three bounded strings and the final byte.
struct FeslUnknown_004311F0
{
    FeslUnknown_004311F0 &operator=(const FeslUnknown_004311F0 &); // 0x004311F0
    int type;
    char text04[0x80];
    char text84[0x20];
    char textA4[0x400];
    char unk4A4;
};
} // namespace Fesl
