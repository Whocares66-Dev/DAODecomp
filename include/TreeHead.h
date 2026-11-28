#pragma once
// sizeof 0x30 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class TreeHead
{
  public:
    int left;            // +0x0
    int parent;          // +0x4
    int right;           // +0x8
    char pad_000C[0x21]; // +0xC nothing proves a field here
    char isNil[3];       // +0x2D
};
typedef char TreeHead_off_left[offsetof(TreeHead, left) == 0x0 ? 1 : -1];
typedef char TreeHead_off_parent[offsetof(TreeHead, parent) == 0x4 ? 1 : -1];
typedef char TreeHead_off_right[offsetof(TreeHead, right) == 0x8 ? 1 : -1];
typedef char TreeHead_off_isNil[offsetof(TreeHead, isNil) == 0x2D ? 1 : -1];
typedef char TreeHead_size[sizeof(TreeHead) == 0x30 ? 1 : -1];
