#include <windows.h>
#include <d3d9.h>
#include <new>
#include <string.h>
#include "Graphics/GraphicsDriverManager.h"

namespace D3DDriver {
class D3DGraphicsDriverManager;
struct CreationParameters { unsigned int adapter; D3DDEVTYPE type; HWND window; DWORD behavior; D3DPRESENT_PARAMETERS pp; };
struct BehaviorOut;
struct DeviceCaps;
void __stdcall ChooseBehaviorFlags(BehaviorOut*, DeviceCaps*);
class CD3DEnumeration;
class D3DGraphicsDriver {
public:
    D3DGraphicsDriver(unsigned int*, bool, D3DGraphicsDriverManager*, HWND);
    virtual ~D3DGraphicsDriver();
#define V4(n) virtual void vf##n##0(); virtual void vf##n##4(); virtual void vf##n##8(); virtual void vf##n##C();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(A) V4(B) V4(C) V4(D) V4(E) V4(F)
    V4(10) V4(11) V4(12) V4(13) V4(14) V4(15) V4(16) V4(17) V4(18) V4(19)
    virtual void vf1A0(); virtual void ApplyWindowStyle();
    void QueryTextureFilterSupport();
    void UpdateAspectCorrection();
    int pad[0x7370/4-1];
};
class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    virtual CD3DEnumeration* GetEnumeration(bool);
    virtual bool ApplyCreationParameterDefaults(int*,int*,int*);
    virtual void ModeSatisfiesRequest();
    virtual void ScoreModeAgainstRequest();
    virtual void FitCreationParametersToMode();
    virtual IDirect3DDevice9* ResetDevice(HWND, CreationParameters*, D3DGraphicsDriver*, bool);
    virtual void FindClosestDisplayResolution();
    virtual bool FindBestCreationParameters(CreationParameters*, int*, int*, HWND, D3DGraphicsDriver*, bool);
    virtual ~D3DGraphicsDriverManager();
    virtual Graphics::GraphicsDriver* AcquireGraphicsDriver(HWND, unsigned int*, unsigned int*, unsigned char, bool, bool, unsigned char, bool, int, int);
    virtual void ReleaseDriver();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    virtual Graphics::ExternalDeviceCaps* BuildExternalDeviceCaps();
    virtual unsigned int vf24();
    bool initialized;
    CD3DEnumeration* enumeration;
    D3DGraphicsDriver* driver;
    int driverRefCount;
};
// FUNCTION: 0x00865860
Graphics::GraphicsDriver* D3DGraphicsDriverManager::AcquireGraphicsDriver(HWND hwnd, unsigned int* __restrict width, unsigned int* __restrict height, unsigned char samples, bool windowed, bool depth, unsigned char stencil, bool vsync, int p9, int p10)
{
    if (driver) { ++driverRefCount; return (Graphics::GraphicsDriver*)driver; }
    GetEnumeration(true);
    int options[15];
    options[0]=2; options[1]=2; options[2]=2; options[3]=0; options[4]=0;
    options[5]=windowed ? 1 : 2;
    options[6]=2; options[7]=0; options[8]=2; options[9]=2;
    options[10]=(stencil || depth) ? 2 : 0;
    options[11]=2; options[12]=0; options[13]=0; options[14]=2;
    CreationParameters cp;
    memset(&cp,0,0x48);
    cp.pp.Windowed=windowed;
    cp.pp.BackBufferWidth=*width;
    cp.adapter=0;
    cp.pp.BackBufferHeight=*height;
    cp.type=*(volatile bool*)&vsync ? D3DDEVTYPE_HAL : D3DDEVTYPE_REF;
    cp.pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
    *(volatile UINT*)&cp.pp.PresentationInterval=0x80000000;
    if (depth) { cp.pp.EnableAutoDepthStencil=1; if (stencil) *(volatile D3DFORMAT*)&cp.pp.AutoDepthStencilFormat=D3DFMT_D24S8; else cp.pp.AutoDepthStencilFormat=D3DFMT_D32; }
    else cp.pp.EnableAutoDepthStencil=0;
    cp.pp.BackBufferFormat=D3DFMT_A8R8G8B8;
    if (!FindBestCreationParameters(&cp,(int*)&cp,options,hwnd,0,false)) return 0;
    IDirect3D9* d3d = (IDirect3D9*)direct3D9;
    bool special = false;
    if (cp.type != D3DDEVTYPE_NULLREF) {
        D3DCAPS9 caps;
        d3d->GetDeviceCaps(cp.adapter,cp.type,&caps);
        ChooseBehaviorFlags((BehaviorOut*)&cp,(DeviceCaps*)&caps);
    } else {
        cp.behavior |= 0x40;
        special = true;
        memset(&cp.pp,0,0x38);
        cp.pp.SwapEffect=D3DSWAPEFFECT_COPY;
    }
    cp.behavior |= 4;
    D3DGraphicsDriver* p = new D3DGraphicsDriver((unsigned int*)&cp, windowed, this, hwnd);
    if (!ResetDevice(hwnd,&cp,p,false) && !special) {
        delete p;
        return 0;
    }
    p->QueryTextureFilterSupport();
    driver=p;
    driverRefCount=1;
    if (p) { p->ApplyWindowStyle(); p->UpdateAspectCorrection(); }
    return (Graphics::GraphicsDriver*)p;
}
}
