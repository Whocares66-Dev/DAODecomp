#pragma once
// Drafted by tools/gen_headers.py for StringTable: verify and fix; every line
// is from what matched files prove.
#include <stddef.h>

namespace ECBase
{
class ECString;
}

class StringTable
{
  public:
    static ECBase::ECString __cdecl GetStringAtOffset(StringTable *blob, int offset); // 0x00474240

    char pad_0000[0x8];   // +0x0 nothing proves a field here
    unsigned char *data;  // +0x8
    char pad_000C[0x220]; // +0xC nothing proves a field here
    int table;            // +0x22C
};
typedef char StringTable_off_data[offsetof(StringTable, data) == 0x8 ? 1 : -1];
typedef char StringTable_off_table[offsetof(StringTable, table) == 0x22C ? 1 : -1];
