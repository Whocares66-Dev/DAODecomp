#pragma once

namespace Graphics
{
class GraphicsCapabilitiesDriver
{
  public:
    // Force standalone emission for the owner unit's destructor and vftable
    // checks.
    __declspec(dllexport) GraphicsCapabilitiesDriver()
    {
        maxVolumeExtent = 0x1000;
        maxTextureHeight = 0x1000;
        maxTextureWidth = 0x1000;
        gpuCount = 1;
        vendor = 2;
        unk14 = 0;
    }
    virtual ~GraphicsCapabilitiesDriver()
    {
    } // slot 0, 0x00867F90
    virtual void vf04() = 0;
    virtual bool IsShaderModel(unsigned int version) = 0;
    virtual bool SupportsShaderModel(unsigned int version) = 0;
    virtual unsigned int GetMaxSimultaneousTextures() = 0;
    virtual unsigned int GetMaxAnisotropy() = 0;
    int maxTextureWidth;  // +0x4 base-of-matched, 2 files
    int maxTextureHeight; // +0x8 base-of-matched, 2 files
    int maxVolumeExtent;  // +0xC base-of-matched, 2 files
    int gpuCount;         // +0x10 base-of-matched, 2 files
    unsigned char unk14;  // +0x14 base-of-matched, 2 files
    char pad_0015[0x3];   // +0x15 unproven
    int vendor;           // +0x18 base-of-matched, 2 files
};
} // namespace Graphics
