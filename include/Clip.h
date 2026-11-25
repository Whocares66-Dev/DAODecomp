#pragma once
// Drafted by tools/gen_headers.py for Clip: verify and fix; every line is from what matched files prove.
#include <stddef.h>

class Clip {
public:

    char pad_0000[0x6C];  // +0x0 nothing proves a field here
    int node;  // +0x6C
};
typedef char Clip_off_node[offsetof(Clip, node) == 0x6C ? 1 : -1];
