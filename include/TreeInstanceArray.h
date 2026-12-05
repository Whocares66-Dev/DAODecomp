#pragma once
// Drafted by tools/gen_headers.py for TreeInstanceArray: verify and fix; every
// line is from what matched files prove. sizeof 0x8 (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class TreeInstance;

class TreeInstanceArray
{
  public:
    TreeInstance *GetData();           // 0x004621C0 (folded)
    void Clear();                      // 0x00A28840
    TreeInstanceArray(unsigned int n); // 0x00A287A0
    void Resize(unsigned int n);       // 0x00A289C0
    // Defined out of line in IRoomLayout.cpp (0x00A289B0, 5B jmp to Clear):
    // ~IRoomLayout 0x00A290E0 calls 0x00A289B0 directly rather than inlining it.
    ~TreeInstanceArray();
    static TreeInstance s_default; // 0x00C1CB00, the element IRoomLayout::ReadTreeInstances
                                   // 0x00A28D50 writes past the end

    TreeInstance *data; // +0x0
    int count;          // +0x4 structs.csv
};
typedef char TreeInstanceArray_off_count[offsetof(TreeInstanceArray, count) == 0x4 ? 1 : -1];
typedef char TreeInstanceArray_size[sizeof(TreeInstanceArray) == 0x8 ? 1 : -1];
