#include <limits>
#include <math.h>
#include "dao_vc8_intrin.h"
#include "Math/Float4.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#include "TexManager.h"
#include "TexManager/DDS.h"
#include "TexManager/DDSResourceHelper.h"
#include "TexManager/FillTGADataOp.h"
#include "TexManager/PendingLoads.h"
#include "TexManager/TexturePool.h"
#include "ChunkPool.h"
#include "TexManager/TextureLoadTask.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/TextureVolume.h"
#include <d3d9.h>
#include <string.h>
#include <ddraw.h>
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"

extern unsigned int g_streamingThreadId;

namespace TexManager
{
unsigned int *g_threadLoadingSlots[2] = {reinterpret_cast<unsigned int *>(&g_graphicsThreadId), &g_streamingThreadId};
ECBase::ECString g_threadLoadingNames[2];
bool g_asyncLoadingEnabled;
bool g_texturePoolEnabled;

// VC8 passes the manager in ecx and this one-word handle reference on the
// stack.
struct TextureReference
{
    TextureManager::TexturePtr *handle;
};
void __fastcall ColorizeMipLevels(TextureManager *manager, TextureReference texture);
Graphics::TextureVolume *CreateVolumeTextureFallback(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                                     const DDSFormat *, int);

Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *, const void *,
                                                             Graphics::GraphicsDriver *, const DDSFormat *, int);
void *CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                           const DDSFormat *, int);
} // namespace TexManager

ECBase::ECString g_gpuMemoryOverTextureName(L"gpumemoryover.dds");
ECBase::ECString g_imageExtensionDds(L".dds");
ECBase::ECString g_imageExtensionTga(L".tga");
ECBase::ECString g_imageExtensionPng(L".png");
ECBase::ECString g_imageExtensionJpg(L".jpg");

// Built at startup (0x00AD3AA0; atexit destructor 0x00AD8BB0), right before TexManager::g_texturePoolEnabled.
#pragma bss_seg(push, ".bss$tm0")
static Multithreading::SynchSafePointer<Graphics::Texture> s_defaultTextureHandle(0);
#pragma bss_seg(pop)

// 0x00844F90 and 0x00844FA0 (folded getters), out of line but visible to the callers below.
__declspec(noinline) inline int TexManager::TextureManager::GetMipSkip()
{
    return mipSkip;
}

__declspec(noinline) inline TexManager::TexturePool *TexManager::TextureManager::GetTexturePool()
{
    return texturePool;
}

__declspec(noinline) inline Graphics::TextureInternal *Graphics::Texture::GetNativeTexture()
{
    return reinterpret_cast<Graphics::TextureInternal *>(nativeTexture);
}

__declspec(noinline) inline unsigned int Graphics::TextureInternal::GetLevels()
{
    return levels;
}

static __forceinline Graphics::TextureInternal *GetInternal(Multithreading::SynchSafePointer<Graphics::Texture> *t)
{
    return t->Get()->GetNativeTexture();
}

static __forceinline void Product(int a, int b, int &out, int &height)
{
    out = (int)((__int64)a * b);
    height = a;
}

struct DimensionsResult
{
    int w, h;
};
static __forceinline DimensionsResult Dimensions(Multithreading::SynchSafePointer<Graphics::Texture> *texture)
{
    DimensionsResult r;
    r.w = GetInternal(texture)->GetWidth();
    r.h = GetInternal(texture)->GetHeight();
    if (r.w == -1)
    {
        r.w = GetInternal(texture)->GetEdgeLength();
        r.h = r.w;
    }
    return r;
}

// FUNCTION: 0x00844ED0
void TexManager::SetThreadLoadingName(unsigned int threadId, const ECBase::ECString &name)
{
    int i = 0;
    do
    {
        if (*g_threadLoadingSlots[i] == threadId)
        {
            g_threadLoadingNames[i] = name;
            return;
        }
        i = i + 1;
    } while (i < 2);
}

// FUNCTION: 0x00844F10
void TexManager::TextureManager::DestroyInstance()
{
    if (s_instance != 0)
    {
        delete s_instance;
        s_instance = 0;
    }
}

// FUNCTION: 0x00AD3AA0 `dynamic initializer for 's_defaultTextureHandle''
// FUNCTION: 0x00AD8BB0 `dynamic atexit destructor for 's_defaultTextureHandle''

// FUNCTION: 0x00844F30
void TexManager::EnableAsyncLoading()
{
    g_asyncLoadingEnabled = true;
}

// FUNCTION: 0x00844F40
void TexManager::TextureManager::SetFlag_0xA9(unsigned char flag, const wchar_t *name)
{
    this->flagA9 = flag;
    if (name != 0)
    {
        g_gpuMemoryOverTextureName.Assign(name);
    }
}

// FUNCTION: 0x00844F60
void TexManager::TextureManager::FlushPendingLoads()
{
    this->pendingLoads->WaitAndClear();
}

// FUNCTION: 0x00844F70
void TexManager::TextureManager::SetMipSkip(int mipSkip)
{
    if (this->mipSkip != mipSkip)
    {
        this->mipSkip = mipSkip;
    }
}

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c39d10 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c39d08 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00AD3950 `dynamic initializer for 'DAT_00c39d10''
// FUNCTION: 0x00AD3960 `dynamic initializer for 'DAT_00c39d08''
