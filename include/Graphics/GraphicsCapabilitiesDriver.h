#pragma once

namespace Graphics
{
class GraphicsCapabilitiesDriver
{
  public:
    GraphicsCapabilitiesDriver()
    {
        maxVolumeExtent = 0x1000;
        maxTextureHeight = 0x1000;
        maxTextureWidth = 0x1000;
        gpuCount = 1;
        vendor = 2;
        aaOverrideEnabled = 0;
    }
    virtual ~GraphicsCapabilitiesDriver()
    {
    } // slot 0, 0x00867F90
    virtual bool vf04() = 0;
    virtual bool IsShaderModel(unsigned int version) = 0;
    virtual bool SupportsShaderModel(unsigned int version) = 0;
    virtual unsigned int GetMaxSimultaneousTextures() = 0;
    virtual unsigned int GetMaxAnisotropy() = 0;
    int maxTextureWidth;             // +0x4 base-of-matched, 2 files
    int maxTextureHeight;            // +0x8 base-of-matched, 2 files
    int maxVolumeExtent;             // +0xC base-of-matched, 2 files
    int gpuCount;                    // +0x10 base-of-matched, 2 files
    unsigned char aaOverrideEnabled; // +0x14 NvAPI_D3D9_QueryAAOverrideMode active
    char pad_0015[0x3];              // +0x15 unproven
    int vendor;                      // +0x18 base-of-matched, 2 files
};
} // namespace Graphics
