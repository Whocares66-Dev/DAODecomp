#include <windows.h>
#include <string.h>
#include "Renderer/GraphicsCommandRing.h"
// Local correction of the verified Texture2D header: add the two matched mutex
// members and use the address-library name GetDynamicData for LockSystemCopy.
#include <string.h>
#include "Graphics/LockedRect.h"
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)
namespace General {  }
namespace Graphics {


class Texture2D;
class TextureInternal : public General::Token, public IMemoryFootprint {
public:
    virtual void Get();
    virtual void BindToStageIfValid() = 0;
    virtual void BindToStage() = 0;
    virtual int vf10();
    virtual int vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void* GetCurrentScene() = 0;
    virtual void vf2C();
    virtual bool WriteLevel(void*, int, int);
    virtual bool ReadRect(int*, void*, int, int);
    virtual bool WriteRect(int*, void*, int, int);
    virtual bool CopyRectFrom(Texture2D*, int*, int*, int, int);
    virtual bool LockTopLevel(int*, int*, int*, void**);
    virtual bool UnlockTopLevel();
    virtual void vf48();
    virtual void CollectResourceFootprint() = 0;
    virtual void HasDeviceTexture() = 0;
    virtual ~TextureInternal() throw();
    TextureInternal();
    void LockMutex();
    void UnlockMutex();
    int pad8; int kind; int format; void* nativeTexture; int registeredMemory; bool flag1C; void* mutex;
};
class Texture2D : public TextureInternal {
public:
    Texture2D();
    virtual void LockLevel(int level, int* rect, LockedRect* lr, int unused) = 0;
    virtual void UnlockLevel(int level) = 0;
    virtual ~Texture2D() throw();
    virtual int vf10() = 0;
    virtual int vf14() = 0;
    virtual void vf24() = 0;
    virtual bool WriteLevel(void*, int, int);
    virtual bool ReadRect(int*, void*, int, int);
    virtual bool WriteRect(int*, void*, int, int);
    virtual bool CopyRectFrom(Texture2D*, int*, int*, int, int);
    virtual bool LockTopLevel(int*, int*, int*, void**);
    virtual bool UnlockTopLevel();
    void GetDynamicData(int, int*, int*);
    void* systemCopy;
    int lockedSpan;
};
}

namespace Graphics {
class GraphicsDriver { public:
 virtual void vf000();
 virtual void ToggleFullscreen();
 virtual void SetDisplayMode();
 virtual void CreateSwapChain();
 virtual void CreateDefaultSwapChain();
 virtual void DestroySwapChain(unsigned);
 virtual void GetDisplaySettings();
 virtual void vfunction7();
 virtual void vfunction8();
 virtual void vfunction9();
 virtual void Present();
 virtual void Clear(unsigned);
 virtual void SetClearColor(float, float, float, float);
 virtual void SetClearDepth(float);
 virtual void SetClearStencil(unsigned);
 virtual void CreateViewport();
 virtual void DestroyViewport(unsigned);
 virtual void SetScissorRect(int*);
 virtual void BeginScene();
 virtual void EndScene();
 virtual void IsInScene();
 virtual void CreateVertexStream();
 virtual void CreateIndexStream();
 virtual void DestroyStream(unsigned);
 virtual void CreateIndexedBatch();
 virtual void CreateBatch();
 virtual void CreateBatchWithPrimitive();
 virtual void DestroyBatch(unsigned);
 virtual void DrawBatch(unsigned, unsigned, unsigned, unsigned, unsigned);
 virtual void DrawBatchRange(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
 virtual void DrawBatchIndexedRange(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
 virtual void CreateEffectFromMemory();
 virtual void CreatePixelShaderFromSource();
 virtual void CreatePixelShaderFromBytecode();
 virtual void CreateVertexShaderFromSource();
 virtual void CreateVertexShaderFromBytecode();
 virtual void DestroyShader(unsigned);
 virtual void SetPixelShader(unsigned);
 virtual void SetVertexShader(unsigned);
 virtual void SetRenderState(int, unsigned);
 virtual void SetSamplerStateUnchecked();
 virtual void SetSamplerState(unsigned, unsigned, unsigned);
 virtual void GetMesh();
 virtual void CreateTexture2D();
 virtual void CreateTextureCubeMap();
 virtual void CreateVolumeTexture();
 virtual void CreateVolumeTextureFromMemory();
 virtual void SetTextureLoadSize();
 virtual void CreateTextureFromMemory();
 virtual void DestroyTexture(unsigned);
 virtual void UpdateTexture();
 virtual void CopyBackBufferToSurface(unsigned, unsigned);
 virtual void CreateBackBufferRenderTarget();
 virtual void CreateTextureRenderTarget();
 virtual void DestroyRenderTarget(unsigned);
 virtual void UnbindRenderTarget(unsigned);
 virtual void StretchRect(unsigned, unsigned, unsigned, unsigned, unsigned);
 virtual void CreateFontGlyphBatch();
 virtual void DestroyFontGlyphBatch(unsigned);
 virtual void PackColor();
 virtual void GetClearColor();
 virtual void LoadMeshFromXFile();
 virtual void GetDevice();
 virtual void vfFC();
 virtual void BindSwapSurface(unsigned);
 virtual void PresentSurfaceRect(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
 virtual void PresentSurface(unsigned);
 virtual void SetRenderTargetTexture();
 virtual void vfunction68(unsigned);
 virtual void vfunction69();
 virtual void vfunction70();
 virtual void SetTexture(unsigned, unsigned);
 virtual void vfunction72();
 virtual void SetShaderConstants();
 virtual void SetShaderParameterBool();
 virtual void SetShaderParameterMatrix();
 virtual void SetShaderParameterVector();
 virtual void SetShaderParameterFloat4();
 virtual void SetShaderParameterScalar();
 virtual void SetShaderParameterData();
 virtual void SetVertexShaderConstantsFloat(unsigned, unsigned, unsigned);
 virtual void SetVertexShaderConstantsInt(unsigned, unsigned, unsigned);
 virtual void SetPixelShaderConstantsFloat(unsigned, unsigned, unsigned);
 virtual void SetPixelShaderConstantsInt(unsigned, unsigned, unsigned);
 virtual void SaveToFile();
 virtual void SaveToFileOther();
 virtual void vf158();
 virtual void vf15C();
 virtual void vf160();
 virtual void vf164();
 virtual void vf168();
 virtual void vf16C();
 virtual void vf170();
 virtual void vf174(unsigned, unsigned, unsigned);
};
}
namespace D3DDriver { class ShaderParameter { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(unsigned, const float*); }; }
namespace ECMemory { void __cdecl Free(void*); }
namespace Graphics {
struct Color { float r,g,b,a; };
struct __declspec(align(16)) CommandVector { float x,y,z,w; CommandVector(): x(0),y(0),z(0),w(1) {} };
struct Rect { unsigned x,y,z,w; };
}
namespace Graphics {
class SwapChain {
public:
    virtual ~SwapChain();
    virtual bool PresentSurfaceRect(int, int, int, int, HWND) = 0;
    virtual bool Present() = 0;
    virtual bool BindSwapSurface() = 0;
    virtual void SaveToFile(const wchar_t*, unsigned, unsigned, Rect, unsigned, bool, int) = 0;
};
class RenderTarget : public General::Token, public IMemoryFootprint {
public:
    virtual ~RenderTarget();
    virtual int vf04();
    virtual int vf08();
    virtual void BindAsRenderTarget(unsigned, bool, bool) = 0;
    virtual void MarkUnbound() = 0;
    virtual void SaveToFile(const wchar_t*, unsigned, Rect, unsigned) = 0;
};
}
namespace Multithreading {
class Task { public: virtual ~Task(); virtual int RunInline(); virtual int Execute(float)=0; virtual void RemoveFromQueue(); virtual int GetStageCount(); int unk4[5]; };
}
namespace Renderer {
class ThreadedGraphicsDriver;
class RenderCommandProcessorTask : public Multithreading::Task { public: Graphics::GraphicsDriver* wrappedDriver; ThreadedGraphicsDriver* threadedDriver; void PlayCommand(GraphicsCommandRing*); };
}
template<class T> __forceinline T Read(Renderer::GraphicsCommandRing* r) { T value=*(T*)r->readCursor; r->readCursor=(char*)r->readCursor+sizeof(T); return value; }
// FUNCTION: 0x00A1EDA0
void Renderer::RenderCommandProcessorTask::PlayCommand(GraphicsCommandRing* ring) {
 int rect[4];
 unsigned cmd=Read<unsigned>(ring);
 switch(cmd) {
 case 0: {
     wrappedDriver->BeginScene();
     break;
     }
 case 1: {
     wrappedDriver->EndScene();
     break;
     }
 case 2: {
     wrappedDriver->Present();
     break;
     }
 case 3: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->Clear(a0);
     break;
     }
 case 4: {
     rect[0]=Read<unsigned>(ring);
     rect[1]=Read<unsigned>(ring);
     rect[2]=Read<unsigned>(ring);
     rect[3]=Read<unsigned>(ring);
     wrappedDriver->SetScissorRect(rect);
     break;
     }
 case 5: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->UnbindRenderTarget(a0);
     break;
     }
 case 6: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->BindSwapSurface(a0);
     break;
     }
 case 7: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->PresentSurface(a0);
     break;
     }
 case 8: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     unsigned a4=Read<unsigned>(ring);
     unsigned a5=Read<unsigned>(ring);
     wrappedDriver->PresentSurfaceRect(a0,a1,a2,a3,a4,a5);
     break;
     }
 case 9: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     ((void (__thiscall*)(void*,unsigned,bool,bool))(*(void***)a0)[3])((void*)a0,a1,a2!=0,a3!=0);
     break;
     }
 case 10: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->vfunction68(a0);
     break;
     }
 case 11: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->SetVertexShader(a0);
     break;
     }
 case 12: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->SetPixelShader(a0);
     break;
     }
 case 13: {
     int a0=Read<int>(ring);
     wrappedDriver->SetRenderState(a0&255,(a0>>8)&255);
     break;
     }
 case 14: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     wrappedDriver->SetSamplerState(a0&255,(a0>>8)&255,a1);
     break;
     }
 case 15: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     wrappedDriver->SetTexture(a0,a1);
     break;
     }
 case 17: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     unsigned a4=Read<unsigned>(ring);
     wrappedDriver->DrawBatch(a0,a3,a4,a1,a2);
     break;
     }
 case 35: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     unsigned a4=Read<unsigned>(ring);
     unsigned a5=Read<unsigned>(ring);
     unsigned a6=Read<unsigned>(ring);
     unsigned a7=Read<unsigned>(ring);
     unsigned a8=Read<unsigned>(ring);
     unsigned a9=Read<unsigned>(ring);
     wrappedDriver->DrawBatchIndexedRange(a0,a3,a4,a5,a6,a7,a8,a9,a1,a2);
     break;
     }
 case 18: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     unsigned a4=Read<unsigned>(ring);
     unsigned a5=Read<unsigned>(ring);
     unsigned a6=Read<unsigned>(ring);
     wrappedDriver->DrawBatchRange(a0,a3,a4,a5,a6,a1,a2);
     break;
     }
 case 16: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     wrappedDriver->CopyBackBufferToSurface(a0,a1);
     break;
     }
 case 33: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     unsigned a4=Read<unsigned>(ring);
     wrappedDriver->StretchRect(a0,a1,a2,a3,a4);
     break;
     }
 case 19: {
     float a=Read<float>(ring);
     float b=Read<float>(ring);
     float c=Read<float>(ring);
     float d=Read<float>(ring);
     wrappedDriver->SetClearColor(a,b,c,d);
     break;
     }
 case 20: {
     float a=Read<float>(ring);
     wrappedDriver->SetClearDepth(a);
     break;
     }
 case 21: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->SetClearStencil(a0);
     break;
     }
 case 24: {
     D3DDriver::ShaderParameter* a0=Read<D3DDriver::ShaderParameter*>(ring);
     unsigned a1=Read<unsigned>(ring);
     Graphics::CommandVector v;
     v.x=Read<float>(ring);
     v.y=Read<float>(ring);
     v.z=Read<float>(ring);
     v.w=Read<float>(ring);
     a0->vf1C(a1,&v.x);
     break;
     }
 case 34: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     ((void (__thiscall*)(void*,unsigned,bool))(*(void***)a0)[4])((void*)a0,a1,a2!=0);
     break;
     }
 case 22: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     ((void (__thiscall*)(void*,unsigned,void*,unsigned))(*(void***)a0)[3])((void*)a0,a1,ring->readCursor,a2);
     ring->SkipBytes(a2);
     break;
     }
 case 23: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     bool a4=Read<unsigned>(ring)!=0;
     if(a3) { if(a4) wrappedDriver->SetVertexShaderConstantsFloat(a0,a1,a2);
     else wrappedDriver->SetVertexShaderConstantsInt(a0,a1,a2);
     } else { if(a4) wrappedDriver->SetPixelShaderConstantsFloat(a0,a1,a2);
     else wrappedDriver->SetPixelShaderConstantsInt(a0,a1,a2);
     } break;
     }
 case 25: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroySwapChain(a0);
     break;
     }
 case 26: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroyViewport(a0);
     break;
     }
 case 27: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroyStream(a0);
     break;
     }
 case 28: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroyBatch(a0);
     break;
     }
 case 29: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroyShader(a0);
     break;
     }
 case 30: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroyTexture(a0);
     break;
     }
 case 31: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroyRenderTarget(a0);
     break;
     }
 case 32: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->DestroyFontGlyphBatch(a0);
     break;
     }
 case 38: {
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     void* buf=(void*)a0;
     char* src=((char* (__thiscall*)(void*))(*(void***)buf)[6])(buf)+a1;
     void* dst=((void* (__thiscall*)(void*,unsigned,unsigned,unsigned))(*(void***)buf)[2])(buf,a1,a2,a3);
     memcpy(dst,src,a2);
     ((void (__thiscall*)(void*))(*(void***)buf)[3])(buf);
     *((char*)buf+0x18)=0;
     break;
     }
 case 37: {
     Graphics::Texture2D* tex=(Graphics::Texture2D*)Read<unsigned>(ring);
     unsigned level=Read<unsigned>(ring);
     rect[0]=Read<unsigned>(ring);
     rect[2]=Read<unsigned>(ring);
     rect[3]=Read<unsigned>(ring);
     rect[1]=Read<unsigned>(ring);
     unsigned flags=Read<unsigned>(ring);
     unsigned size=Read<unsigned>(ring);
     Graphics::LockedRect dst;
     tex->LockLevel(level,rect,&dst,flags);
     Graphics::LockedRect src;
     tex->LockMutex();
     tex->GetDynamicData(0,rect,(int*)&src);
     memcpy(dst.bits,src.bits,size);
     tex->UnlockMutex();
     tex->UnlockLevel(level);
     break;
     }
 case 36: {
     unsigned a0=Read<unsigned>(ring);
     wrappedDriver->vf174(a0,a0+0x200,a0+0x400);
     ECMemory::Free((void*)a0);
     break;
     }
 case 39: {
     Graphics::SwapChain* obj=Read<Graphics::SwapChain*>(ring);
     wchar_t path[512];
     memcpy(path,ring->readCursor,1024);
     ring->readCursor=(char*)ring->readCursor+1024;
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     unsigned a4=Read<unsigned>(ring);
     unsigned a5=Read<unsigned>(ring);
     unsigned a6=Read<unsigned>(ring);
     unsigned a7=Read<unsigned>(ring);
     Graphics::Rect rect;
     rect.x=a2;
     rect.y=a3;
     rect.z=a4;
     rect.w=a5;
     obj->SaveToFile(path,a0,a1,rect,a6,a7!=0,-1);
     break;
     }
 case 40: {
     Graphics::RenderTarget* obj=Read<Graphics::RenderTarget*>(ring);
     wchar_t path[512];
     memcpy(path,ring->readCursor,1024);
     ring->readCursor=(char*)ring->readCursor+1024;
     unsigned a0=Read<unsigned>(ring);
     unsigned a1=Read<unsigned>(ring);
     unsigned a2=Read<unsigned>(ring);
     unsigned a3=Read<unsigned>(ring);
     unsigned a4=Read<unsigned>(ring);
     unsigned a5=Read<unsigned>(ring);
     Graphics::Rect rect;
     rect.x=a1;
     rect.y=a2;
     rect.z=a3;
     rect.w=a4;
     obj->SaveToFile(path,a0,rect,a5);
     break;
     }
 }
 InterlockedDecrement((long*)&ring->pendingCommands);
}
