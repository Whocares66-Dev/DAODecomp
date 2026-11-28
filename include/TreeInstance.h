#pragma once
// sizeof 0x50 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include <xmmintrin.h>

class __declspec(align(16)) TreeInstance
{
  public:
    TreeInstance();  // 0x00A28620
    ~TreeInstance(); // 0x005BDCF0

    int id; // +0x0 (copied by TreeInstanceArray::Resize 0x00A289C0)
    // +0x4..+0xF: natural alignment padding to 16-byte vec
    union {
        __m128 vec;
        struct
        {
            float unk10; // +0x10
            float unk14; // +0x14
            float unk18; // +0x18
            float unk1C; // +0x1C
        };
    };
    union {
        struct
        {
            float f20, f24, f28, f2C;
        } rot;
        struct
        {
            float unk20; // +0x20
            float unk24; // +0x24
            float unk28; // +0x28
            float unk2C; // +0x2C
        };
    };
    float f30; // +0x30 (copied by TreeInstanceArray::Resize 0x00A289C0)
    union {
        struct
        {
            int i34, i38, i3C, i40;
        } ints34;
        struct
        {
            float unk34; // +0x34
            float unk38; // +0x38
            float unk3C; // +0x3C
            float unk40; // +0x40
        };
    };
    unsigned char c44;  // +0x44 (copied by TreeInstanceArray::Resize 0x00A289C0)
    char pad_0045[0xB]; // +0x45 to the end, nothing proves a field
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
