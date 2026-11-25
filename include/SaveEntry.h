#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class SaveEntry {
public:

    int a;  // +0x0
    int b;  // +0x4
    int c;  // +0x8
};
typedef char SaveEntry_off_a[offsetof(SaveEntry, a) == 0x0 ? 1 : -1];
typedef char SaveEntry_off_b[offsetof(SaveEntry, b) == 0x4 ? 1 : -1];
typedef char SaveEntry_off_c[offsetof(SaveEntry, c) == 0x8 ? 1 : -1];
typedef char SaveEntry_size[sizeof(SaveEntry) == 0xC ? 1 : -1];
