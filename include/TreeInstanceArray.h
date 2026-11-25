#pragma once
// Drafted by tools/gen_headers.py for TreeInstanceArray: verify and fix; every line is from what matched files prove.
// sizeof 0x8 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class TreeInstanceArray {
public:
    void Clear();  // 0x00A28840
    TreeInstanceArray(unsigned int n);  // 0x00A287A0
    void Resize(unsigned int n);  // 0x00A289C0

    char pad_0000[0x4];  // +0x0 nothing proves a field here
    int count;  // +0x4 structs.csv
};
typedef char TreeInstanceArray_off_count[offsetof(TreeInstanceArray, count) == 0x4 ? 1 : -1];
typedef char TreeInstanceArray_size[sizeof(TreeInstanceArray) == 0x8 ? 1 : -1];
