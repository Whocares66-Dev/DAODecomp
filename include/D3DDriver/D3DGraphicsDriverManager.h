#pragma once
// D3DDriver::D3DGraphicsDriverManager: the one Direct3D 9 driver manager
// (function-static instance behind Get(), size 0x90; vftable 0x00B2DB7C: the
// base's slots 0 to 9, then 10 to 17 of its own). The members at +4..+0x33
// belong to Graphics::GraphicsDriverManager (the embedded ExternalDeviceCaps,
// the IDirect3D9 at +0x2C, the capabilities manager at +0x30).
#include "D3DDriver/D3DGraphicsDriver.h"
#include <stddef.h>
#include "Graphics/GraphicsDriverManager.h"

class D3DDeviceCombo;
class CD3DEnumeration; // global, no namespace (address library:
                       // CD3DEnumeration::Get 0x0086DF60)

namespace D3DDriver
{

// 0x48 bytes: what ResetDevice creates the device from (copied to
// D3DGraphicsDriver+0x12C).
struct CreationParameters
{
    unsigned int adapter;
    D3DDEVTYPE type;
    D3DFORMAT adapterFormat;
    DWORD behavior;
    D3DPRESENT_PARAMETERS pp;
};

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager
{
  public:
    D3DGraphicsDriverManager();          // 0x008678A0
    virtual ~D3DGraphicsDriverManager(); // slot 0, 0x00866CB0 (deleting), body
                                         // 0x00866C30
    virtual D3DGraphicsDriver *AcquireGraphicsDriver(HWND hwnd, unsigned int *width, unsigned int *height,
                                                     unsigned char samples, bool windowed, bool depth,
                                                     unsigned char stencil, bool vsync, int p9,
                                                     int p10); // slot 1, 0x00865860
    virtual void ReleaseDriver();                              // slot 2, 0x00865410
    virtual bool Initialize();                                 // slot 3, 0x008653C0
    virtual void Shutdown();                                   // slot 4, 0x00865370
    virtual Graphics::GraphicsCapabilitiesDriverManager *vf14();                                        // slot 5, 0x004431A0 (capabilitiesManager)
    virtual void DestroyDriver();                              // slot 6, 0x00865830
    virtual Graphics::GraphicsDriver *GetCurrentDriver();      // slot 7, 0x008653B0 (jmp to Graphics::GetCurrentDriver
                                                               // 0x005278C0)
    virtual Graphics::ExternalDeviceCaps *BuildExternalDeviceCaps(); // slot 8, 0x008678E0
    virtual unsigned int vf24();                                     // slot 9, returns videoMemoryMiB (folded with a
                                                                     // stub returning the dword at +0x8C)
    virtual CD3DEnumeration *GetEnumeration(bool rebuild);           // slot 10, 0x00865B00
    virtual bool ApplyCreationParameterDefaults(CreationParameters *defaults, const CreationParameters *request,
                                                int *options); // slot 11, 0x00865420
    virtual bool ModeSatisfiesRequest(D3DDeviceCombo *combo, const CreationParameters *request,
                                      int *options); // slot 12, 0x008667D0
    virtual float ScoreModeAgainstRequest(D3DDeviceCombo *combo, const CreationParameters *request,
                                          D3DDISPLAYMODE *mode); // slot 13, 0x00866410
    virtual bool FitCreationParametersToMode(CreationParameters *output, D3DDeviceCombo *combo, const CreationParameters *request,
                                             int *options,
                                             HWND hwnd); // slot 14, 0x00866E00 (ret 0x14; FindBestCreationParameters
                                                         // 0x00865F20 passes its result block first)
    virtual IDirect3DDevice9 *ResetDevice(HWND hwnd, CreationParameters *parameters, D3DGraphicsDriver *driver,
                                          bool test); // slot 15, 0x00865B40
    virtual bool FindClosestDisplayResolution(D3DDeviceCombo *combo, D3DDISPLAYMODE wanted,
                                              D3DDISPLAYMODE *out); // slot 16, 0x00866250
    virtual bool FindBestCreationParameters(CreationParameters *output, const CreationParameters *request, int *options, HWND hwnd,
                                            D3DGraphicsDriver *device,
                                            bool test); // slot 17, 0x00865F20
    void QueryVideoMemory();                            // 0x00865660
    static D3DGraphicsDriverManager *Get();             // 0x00867E30

    bool initialized;                   // +0x34
    CD3DEnumeration *enumeration;       // +0x38
    D3DGraphicsDriver *driver;          // +0x3C
    int driverRefCount;                 // +0x40
    int bestAdapterIndex;               // +0x44
    int bestDeviceIndex;                // +0x48
    int bestComboIndex;                 // +0x4C
    D3DPRESENT_PARAMETERS presentation; // +0x50 (ResetDevice 0x00865B40 copies the device's)
    HWND deviceWindow;                  // +0x88 (ResetDevice 0x00865B40)
    unsigned int videoMemoryMiB;        // +0x8C
};
typedef char D3DGraphicsDriverManager_off_initialized[offsetof(D3DGraphicsDriverManager, initialized) == 0x34 ? 1 : -1];
typedef char D3DGraphicsDriverManager_off_enumeration[offsetof(D3DGraphicsDriverManager, enumeration) == 0x38 ? 1 : -1];
typedef char D3DGraphicsDriverManager_off_driver[offsetof(D3DGraphicsDriverManager, driver) == 0x3C ? 1 : -1];
typedef char
    D3DGraphicsDriverManager_off_driverRefCount[offsetof(D3DGraphicsDriverManager, driverRefCount) == 0x40 ? 1 : -1];
typedef char
    D3DGraphicsDriverManager_off_bestComboIndex[offsetof(D3DGraphicsDriverManager, bestComboIndex) == 0x4C ? 1 : -1];
typedef char
    D3DGraphicsDriverManager_off_videoMemoryMiB[offsetof(D3DGraphicsDriverManager, videoMemoryMiB) == 0x8C ? 1 : -1];
typedef char D3DGraphicsDriverManager_size[sizeof(D3DGraphicsDriverManager) == 0x90 ? 1 : -1];
} // namespace D3DDriver
