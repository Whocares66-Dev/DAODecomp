#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class DeletingMap {
public:
    void DeleteAll();  // 0x0062B530

    int unk0;  // +0x0
    void* head;  // +0x4
    unsigned size;  // +0x8
};
typedef char DeletingMap_off_unk0[offsetof(DeletingMap, unk0) == 0x0 ? 1 : -1];
typedef char DeletingMap_off_head[offsetof(DeletingMap, head) == 0x4 ? 1 : -1];
typedef char DeletingMap_off_size[offsetof(DeletingMap, size) == 0x8 ? 1 : -1];
typedef char DeletingMap_size[sizeof(DeletingMap) == 0xC ? 1 : -1];
