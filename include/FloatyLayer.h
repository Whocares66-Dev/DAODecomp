#pragma once
// Drafted by tools/gen_headers.py for FloatyLayer: verify and fix; every line is from what matched files prove.
#include <stddef.h>

class FloatyLayer {
public:
    static FloatyLayer* Get();  // 0x00523880

    char pad_0000[0x15];  // +0x0 nothing proves a field here
    unsigned char unk15;  // +0x15
    char pad_0016[0x2];  // +0x16 nothing proves a field here
    int stageWidth;  // +0x18
    int stageHeight;  // +0x1C
};
typedef char FloatyLayer_off_unk15[offsetof(FloatyLayer, unk15) == 0x15 ? 1 : -1];
typedef char FloatyLayer_off_stageWidth[offsetof(FloatyLayer, stageWidth) == 0x18 ? 1 : -1];
typedef char FloatyLayer_off_stageHeight[offsetof(FloatyLayer, stageHeight) == 0x1C ? 1 : -1];
