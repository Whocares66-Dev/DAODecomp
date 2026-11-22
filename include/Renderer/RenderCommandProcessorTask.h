#pragma once

#include <windows.h>
#undef Yield
#include <string.h>
namespace Renderer {
class GraphicsCommandRing {
public:
    void SkipBytes(unsigned int byteCount);
    char pad0[0x600000];
    void* writeCursor;              // +0x600000
    void* readCursor;               // +0x600004
    int unk600008;
    int freeBytes;                  // +0x60000C
    volatile int pendingCommands;  // +0x600010
    int unk600014;
};
}

// Texture declarations retain the mutex methods used by command playback.
#include "Graphics/LockedRect.h"
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)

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
class ThreadManager {
public:
    static ThreadManager* Get();
    bool IsShuttingDown();
};
void Yield();
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
protected:
    int unk4[5];
};
}

namespace Renderer {
class ThreadedGraphicsDriver {
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
    virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
    virtual void slot08(); virtual void slot09(); virtual void slot0A(); virtual void slot0B();
    virtual void slot0C(); virtual void slot0D(); virtual void slot0E(); virtual void slot0F();
    virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13();
    virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19(); virtual void slot1A(); virtual void slot1B();
    virtual void slot1C(); virtual void slot1D(); virtual void slot1E(); virtual void slot1F();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot2A(); virtual void slot2B();
    virtual void slot2C(); virtual void slot2D(); virtual void slot2E(); virtual void slot2F();
    virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33();
    virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37();
    virtual void slot38(); virtual void slot39(); virtual void slot3A(); virtual void slot3B();
    virtual void slot3C(); virtual void slot3D(); virtual void slot3E();
    virtual Graphics::GraphicsDriver* GetWrappedDriver();
    int unk4;
    GraphicsCommandRing* commandRing;  // +0x08
};
}

namespace Renderer {
class RenderCommandProcessorTask : public Multithreading::Task {
public:
    RenderCommandProcessorTask(ThreadedGraphicsDriver* threadedDriver);
    virtual int Execute(float unused);
    void DrainAndReset();
    void PlayCommand(GraphicsCommandRing* ring);
    Graphics::GraphicsDriver* wrappedDriver;  // +0x18
    ThreadedGraphicsDriver* threadedDriver;  // +0x1C
};
}
