// Candidate for 0x00865B00 D3DDriver::D3DGraphicsDriverManager::GetEnumeration.

#include "Graphics/GraphicsDriverManager.h"  // verified class header (tools/adopt.py)
namespace Graphics {





}

class CD3DEnumeration {
public:
    static CD3DEnumeration* Get();
    void EnumerateAdapters(void* d3d, void* isShaderModel2Capable);
};

namespace D3DDriver {

bool IsShaderModel2Capable();

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    D3DGraphicsDriverManager();
    virtual CD3DEnumeration* GetEnumeration(bool param_1);
    virtual void ApplyCreationParameterDefaults();
    virtual void ModeSatisfiesRequest();
    virtual void ScoreModeAgainstRequest();
    virtual void FitCreationParametersToMode();
    virtual void ResetDevice();
    virtual void FindClosestDisplayResolution();
    virtual void FindBestCreationParameters();
    virtual ~D3DGraphicsDriverManager();
    virtual Graphics::GraphicsDriver* AcquireGraphicsDriver(HWND__*, unsigned int*, unsigned int*, unsigned char, bool, bool, unsigned char, bool, int, int);
    virtual void ReleaseDriver();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    virtual Graphics::ExternalDeviceCaps* BuildExternalDeviceCaps();
    virtual unsigned int vf24();
    bool initialized;          // +0x34
    CD3DEnumeration* enumeration;  // +0x38
    void* driver;              // +0x3C
    int driverRefCount;        // +0x40
    int bestAdapterIndex;      // +0x44
    int bestDeviceIndex;       // +0x48
    int bestComboIndex;        // +0x4C
    int pad50[15];             // +0x50..+0x8C
    unsigned int videoMemoryMiB; // +0x8C
};

// FUNCTION: 0x00865B00
CD3DEnumeration* D3DGraphicsDriverManager::GetEnumeration(bool param_1)
{
    CD3DEnumeration* p = enumeration;
    if (p == 0) {
        CD3DEnumeration* g = CD3DEnumeration::Get();
        enumeration = g;
        p = g;
    }
    else if (!param_1) {
        return p;
    }
    p->EnumerateAdapters((void*)direct3D9, (void*)IsShaderModel2Capable);
    return p;
}

}
