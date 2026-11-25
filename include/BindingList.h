#pragma once
// sizeof 0x4 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class BindingList {
public:

    int unk0;  // +0x0
};
typedef char BindingList_off_unk0[offsetof(BindingList, unk0) == 0x0 ? 1 : -1];
typedef char BindingList_size[sizeof(BindingList) == 0x4 ? 1 : -1];
