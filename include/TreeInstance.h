#pragma once
// sizeof 0x50 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class TreeInstance {
public:
    TreeInstance();  // 0x00A28620

    char pad_0000[0x10];  // +0x0 nothing proves a field here
    float unk10;  // +0x10
    float unk14;  // +0x14
    float unk18;  // +0x18
    char pad_001C[0x4];  // +0x1C nothing proves a field here
    float unk20;  // +0x20
    float unk24;  // +0x24
    float unk28;  // +0x28
    float unk2C;  // +0x2C
    char pad_0030[0x4];  // +0x30 nothing proves a field here
    float unk34;  // +0x34
    float unk38;  // +0x38
    float unk3C;  // +0x3C
    float unk40;  // +0x40
    char pad_0044[0xC];  // +0x44 to the end, nothing proves a field
};
typedef char TreeInstance_off_unk10[offsetof(TreeInstance, unk10) == 0x10 ? 1 : -1];
typedef char TreeInstance_off_unk14[offsetof(TreeInstance, unk14) == 0x14 ? 1 : -1];
typedef char TreeInstance_off_unk18[offsetof(TreeInstance, unk18) == 0x18 ? 1 : -1];
typedef char TreeInstance_off_unk20[offsetof(TreeInstance, unk20) == 0x20 ? 1 : -1];
typedef char TreeInstance_off_unk24[offsetof(TreeInstance, unk24) == 0x24 ? 1 : -1];
typedef char TreeInstance_off_unk28[offsetof(TreeInstance, unk28) == 0x28 ? 1 : -1];
typedef char TreeInstance_off_unk2C[offsetof(TreeInstance, unk2C) == 0x2C ? 1 : -1];
typedef char TreeInstance_off_unk34[offsetof(TreeInstance, unk34) == 0x34 ? 1 : -1];
typedef char TreeInstance_off_unk38[offsetof(TreeInstance, unk38) == 0x38 ? 1 : -1];
typedef char TreeInstance_off_unk3C[offsetof(TreeInstance, unk3C) == 0x3C ? 1 : -1];
typedef char TreeInstance_off_unk40[offsetof(TreeInstance, unk40) == 0x40 ? 1 : -1];
typedef char TreeInstance_size[sizeof(TreeInstance) == 0x50 ? 1 : -1];
