#pragma once

namespace D3DDriver {
class D3DDisplaySettings {
public:
    void SetFlags(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    char pad_0000[0x39];  // +0x0 unproven
    unsigned char flag39;  // +0x39 own, 1 files
    unsigned char flag3A;  // +0x3A own, 1 files
    unsigned char flag3B;  // +0x3B own, 1 files
    unsigned char flag3C;  // +0x3C own, 1 files
};
}
