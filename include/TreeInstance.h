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
    // +0x4..+0xF: natural alignment padding to 16-byte position
    union {
        __m128 position;
        struct
        {
            float positionX; // +0x10
            float positionY; // +0x14
            float positionZ; // +0x18
            float unk1C;     // +0x1C
        };
    };
    union {
        struct
        {
            float x, y, z, w;
        } orientation;
        struct
        {
            float rotationX; // +0x20
            float rotationY; // +0x24
            float rotationZ; // +0x28
            float rotationW; // +0x2C
        };
    };
    float scale; // +0x30 (copied by TreeInstanceArray::Resize 0x00A289C0)
    union {
        struct
        {
            int i34, i38, i3C, i40;
        } tintBits;
        struct
        {
            float tintRed;   // +0x34
            float tintGreen; // +0x38
            float tintBlue;  // +0x3C
            float tintAlpha; // +0x40
        };
    };
    unsigned char drawDistance; // +0x44 (copied by TreeInstanceArray::Resize 0x00A289C0)
    char pad_0045[0xB];         // +0x45 to the end, nothing proves a field
};
typedef char TreeInstance_off_positionX[offsetof(TreeInstance, positionX) == 0x10 ? 1 : -1];
typedef char TreeInstance_off_positionY[offsetof(TreeInstance, positionY) == 0x14 ? 1 : -1];
typedef char TreeInstance_off_positionZ[offsetof(TreeInstance, positionZ) == 0x18 ? 1 : -1];
typedef char TreeInstance_off_rotationX[offsetof(TreeInstance, rotationX) == 0x20 ? 1 : -1];
typedef char TreeInstance_off_rotationY[offsetof(TreeInstance, rotationY) == 0x24 ? 1 : -1];
typedef char TreeInstance_off_rotationZ[offsetof(TreeInstance, rotationZ) == 0x28 ? 1 : -1];
typedef char TreeInstance_off_rotationW[offsetof(TreeInstance, rotationW) == 0x2C ? 1 : -1];
typedef char TreeInstance_off_tintRed[offsetof(TreeInstance, tintRed) == 0x34 ? 1 : -1];
typedef char TreeInstance_off_tintGreen[offsetof(TreeInstance, tintGreen) == 0x38 ? 1 : -1];
typedef char TreeInstance_off_tintBlue[offsetof(TreeInstance, tintBlue) == 0x3C ? 1 : -1];
typedef char TreeInstance_off_tintAlpha[offsetof(TreeInstance, tintAlpha) == 0x40 ? 1 : -1];
typedef char TreeInstance_size[sizeof(TreeInstance) == 0x50 ? 1 : -1];
