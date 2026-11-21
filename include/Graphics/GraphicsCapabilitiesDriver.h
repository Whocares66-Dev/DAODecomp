#pragma once

namespace Graphics {
class GraphicsCapabilitiesDriver {
public:
    virtual ~GraphicsCapabilitiesDriver();  // slot 0, 0x00867F90
    virtual void vf04() = 0;
    virtual bool IsShaderModel(unsigned int version) = 0;
    virtual bool SupportsShaderModel(unsigned int version) = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    int unk04;  // +0x4 base-of-matched, 2 files
    int unk08;  // +0x8 base-of-matched, 2 files
    int unk0C;  // +0xC base-of-matched, 2 files
    int gpuCount;  // +0x10 base-of-matched, 2 files
    unsigned char unk14;  // +0x14 base-of-matched, 2 files
    char pad_0015[0x3];  // +0x15 unproven
    int vendor;  // +0x18 base-of-matched, 2 files
};
}

