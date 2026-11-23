#include <windows.h>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#define throw()
#include "Graphics/Texture2D.h"  // verified class header (tools/adopt.py)
#undef throw
#include "D3DDriver/D3DTextureMixIn.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DResetable.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {
inline D3DTextureMixIn::~D3DTextureMixIn() {}

class D3DTexture2D : public Graphics::Texture2D, public D3DTextureMixIn, public D3DResetable {
public:
    virtual ~D3DTexture2D();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void BindToStageIfValid();
    virtual void BindToStage();
    virtual int vf10();
    virtual int vf14();
    virtual void vf24();
    virtual void* GetCurrentScene();
    virtual void CollectResourceFootprint();
    virtual void HasDeviceTexture();
    virtual void LockLevel(int level, int* rect, Graphics::LockedRect* lr, int unused);
    virtual void UnlockLevel(int level);
    virtual void _purecall();
    virtual void ReleaseForReset(int unused);
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int unused);
    int unk44, unk48;
    IDirect3DTexture9* deviceTexture;
};
}

// FUNCTION: 0x00874E60
D3DDriver::D3DTexture2D::~D3DTexture2D()
{
    if (deviceTexture != 0) {
        deviceTexture->Release();
        deviceTexture = 0;
    }
}
