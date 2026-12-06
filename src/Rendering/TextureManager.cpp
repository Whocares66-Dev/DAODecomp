// The original translation unit of the object 0x00844ED0..0x008477B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
#include "TexManager/TextureManager.h"
#include "Graphics/Texture2D.h"
#include "Graphics.h"
#include "Multithreading/ScopedLock.h"
#include "Resource.h"
#include "Renderer/ScaleformRenderer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECFileAccess/FileAccess.h"
#include "ResourceHandle.h"
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)
#include "Multithreading/SynchSafePointer.h"
#include "Resources.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"

template <> void std::vector<void *>::push_back(void *const &);

template __declspec(noinline) void std::vector<TexManager::TextureLoadTask *>::resize(unsigned int);

extern unsigned int g_streamingThreadId;

namespace TexManager
{
unsigned int *g_threadLoadingSlots[2] = {reinterpret_cast<unsigned int *>(&g_graphicsThreadId), &g_streamingThreadId};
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

float DAT_00c39d10 = std::numeric_limits<float>::infinity();
double DAT_00c39d08 = std::numeric_limits<double>::infinity();

namespace TexManager
{
ECBase::ECString g_threadLoadingNames[2];
} // namespace TexManager

ECBase::ECString g_imageExtensionDds(L".dds");
ECBase::ECString g_imageExtensionTga(L".tga");
ECBase::ECString g_imageExtensionPng(L".png");
ECBase::ECString g_imageExtensionJpg(L".jpg");
ECBase::ECString g_defaultMissingTextureName(L"default_missing");
ECBase::ECString g_defaultBlackCubemapName(L"default_blackcubemap");
ECBase::ECString g_gpuMemoryOverTextureName(L"gpumemoryover.dds");
ECBase::ECString g_ddsExtension(L"dds");

// FUNCTION: 0x00AD3950 `dynamic initializer for 'DAT_00c39d10''
// FUNCTION: 0x00AD3960 `dynamic initializer for 'DAT_00c39d08''
// FUNCTION: 0x00AD3970 TexManager::`dynamic initializer for 'g_threadLoadingNames''
// FUNCTION: 0x00AD8AF0 TexManager::`dynamic atexit destructor for 'g_threadLoadingNames''
// FUNCTION: 0x00AD39A0 `dynamic initializer for 'g_imageExtensionDds''
// FUNCTION: 0x00AD8B10 `dynamic atexit destructor for 'g_imageExtensionDds''
// FUNCTION: 0x00AD39C0 `dynamic initializer for 'g_imageExtensionTga''
// FUNCTION: 0x00AD8B20 `dynamic atexit destructor for 'g_imageExtensionTga''
// FUNCTION: 0x00AD39E0 `dynamic initializer for 'g_imageExtensionPng''
// FUNCTION: 0x00AD8B30 `dynamic atexit destructor for 'g_imageExtensionPng''
// FUNCTION: 0x00AD3A00 `dynamic initializer for 'g_imageExtensionJpg''
// FUNCTION: 0x00AD8B40 `dynamic atexit destructor for 'g_imageExtensionJpg''
// FUNCTION: 0x00AD3A20 `dynamic initializer for 'g_defaultMissingTextureName''
// FUNCTION: 0x00AD8B50 `dynamic atexit destructor for 'g_defaultMissingTextureName''
// FUNCTION: 0x00AD3A40 `dynamic initializer for 'g_defaultBlackCubemapName''
// FUNCTION: 0x00AD8B60 `dynamic atexit destructor for 'g_defaultBlackCubemapName''
// FUNCTION: 0x00AD3A60 `dynamic initializer for 'g_gpuMemoryOverTextureName''
// FUNCTION: 0x00AD8B70 `dynamic atexit destructor for 'g_gpuMemoryOverTextureName''
// FUNCTION: 0x00AD3A80 `dynamic initializer for 'g_ddsExtension''
// FUNCTION: 0x00AD8BA0 `dynamic atexit destructor for 'g_ddsExtension''

// FUNCTION: 0x00AD3AA0 `dynamic initializer for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> >::s_default''
// FUNCTION: 0x00AD8BB0 `dynamic atexit destructor for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Texture> >::s_default''
template <>
TexManager::TextureManager::TexturePtr ECBase::ECDynArray<TexManager::TextureManager::TexturePtr>::s_default(0);

extern const int DAT_00B2B4C0;

namespace TexManager
{
struct TGAHdr
{
    int prefix[3];
    unsigned short width;
    unsigned short height;
    unsigned char bpp;
    unsigned char desc;
};

struct TGAFmt
{
    int srcBpp;
    int dstBpp;
    int format;
};

} // namespace TexManager

namespace
{
using TexManager::TGAFmt;

using TexManager::TGAHdr;

__forceinline unsigned MaxU(unsigned a, unsigned b)
{
    return a > b ? a : b;
}

} // namespace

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

namespace TexManager
{
struct DDSFileHeader;

void *MakeTexture(const DDSFileHeader *header, const void *data, Graphics::GraphicsDriver *driver, int flags);

Graphics::Texture2D *CreateTextureFromTGA(void *header, Graphics::GraphicsDriver *driver);

} // namespace TexManager

typedef TexManager::TextureManager::TexturePtr SSP;

typedef TexManager::TextureManager::TextureMap TextureMap;

template <> __declspec(noinline) void TextureMap::Map::_Mybase::const_iterator::_Inc()
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    if (_Isnil(_Ptr))
    {
        _SCL_SECURE_OUT_OF_RANGE;
    }
    else if (!_Isnil(_Right(_Ptr)))
    {
        _Ptr = _Min(_Right(_Ptr));
    }
    else
    {
        _Nodeptr parent;
        while (!_Isnil(parent = _Parent(_Ptr)) && _Ptr == _Right(parent))
        {
            _Ptr = parent;
        }
        _Ptr = parent;
    }
}

template <> inline __declspec(noinline) bool SSP::operator==(const SSP &other) const
{
    return target == other.target;
}

static __forceinline void BeginTextureMap(const TextureMap &textures, TextureMap::Iterator &entry)
{
    if (textures.map.size() == 0)
    {
        entry.valid = false;
    }
    else
    {
        entry.it = textures.map.begin();
        entry.valid = true;
    }
}

extern ECBase::ECString g_emptyString;

extern int g_textureQuality;

extern unsigned char g_textureManagerCreated;

extern Eclipse::IGraphicsInternal *g_graphics;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

extern const unsigned int DAT_00AF046C;

extern const unsigned int DAT_00AF0468;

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

// FUNCTION: 0x00844FB0
void TexManager::TextureManager::SetNextTextureSize(int width, int height)
{
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
    if (drv != 0)
    {
        drv->SetTextureLoadSize(width, height);
    }
}

// FUNCTION: 0x00844FE0
void TexManager::TextureManager::ReleaseDeviceTexture(Graphics::TextureInternal *texture)
{
    if (texture != 0)
    {
        if (texture->flag1C)
        {
            texturePool->ReleaseTexture(texture);
            return;
        }
        Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
        if (driver != 0)
        {
            driver->DestroyTexture(texture);
        }
    }
}

// FUNCTION: 0x00845020
void TexManager::TextureManager::Shutdown()
{
    PendingLoads *loads = pendingLoads;
    if (loads != 0)
    {
        delete loads;
    }
    TexturePool *pool = texturePool;
    pendingLoads = 0;
    if (pool != 0)
    {
        delete pool;
    }
    texturePool = 0;
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    driver->DestroyTexture(submitResource);
    submitResource = 0;
}

// FUNCTION: 0x008450A0
int TexManager::TextureManager::GetImageFormat(const ECBase::ECString *wpath)
{
    const ECBase::ECString *s = wpath;
    int result = 4;
    if ((int)s->size() > 4)
    {
        ECBase::ECString ext = s->CheckedSubstring(s->size() - 4, 0xffffffff);
        if (ext.operator==(g_imageExtensionDds))
        {
            result = 0;
        }
        else if (ext.operator==(g_imageExtensionTga))
        {
            result = 1;
        }
        else if (ext.operator==(g_imageExtensionPng))
        {
            result = 2;
        }
        else if (ext.operator==(g_imageExtensionJpg))
        {
            result = 3;
        }
    }
    return result;
}

static __forceinline Math::Vector4f *AsVec4(Math::Float4 *p)
{
    return reinterpret_cast<Math::Vector4f *>(p);
}

// FUNCTION: 0x00845190
void __fastcall TexManager::ColorizeMipLevels(TextureManager *, TextureReference reference)
{
    Graphics::Texture2D *tex;
    DimensionsResult dims = Dimensions(reference.handle);
    int w = dims.w, h = dims.h;
    int levels = (int)GetInternal(reference.handle)->GetLevels();
    Math::Float4 c[2];
    c[0].x = 0.0f;
    int count, mipH;
    Product(h, w, count, mipH);
    c[0].y = 255.0f;
    c[0].z = 0.0f;
    c[0].w = 255.0f;
    c[1].x = 255.0f;
    c[1].y = 0.0f;
    c[1].z = 0.0f;
    c[1].w = 255.0f;
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    tex = dev->CreateTexture2D(w, h, levels, 0, 3, 1);
    reference.handle->Get()->ReleaseNative();
    if (levels == 0)
    {
        levels = 1;
    }
    for (int i = 0; i < levels; ++i)
    {
        Graphics::LockedRect lr;
        RECT r;
        r.bottom = mipH;
        r.top = 0;
        r.left = 0;
        r.right = w;
        tex->LockLevel(i, &r, &lr, 0);
        unsigned int *bits = (unsigned int *)lr.bits;
        float t;
        if (i == 0)
        {
            t = 0.0f;
        }
        else
        {
            t = (float)i / (levels - 1);
            t = sqrtf(t);
            t = sqrtf(t);
        }
        Math::Float4 a;
        Math::Float4 b;
        Math::Float4 sum;
        reinterpret_cast<Math::VectorUA4f *>(Math::Vector4f::Scaled_cdecl(AsVec4(&b), t, AsVec4(&c[1])))
            ->Add(&sum, Math::Vector4f::Scaled_cdecl(AsVec4(&a), 1.0f - t, AsVec4(&c[0])));
        unsigned int color = dev->PackColor(&sum.x);
        for (int k = 0; k < count; ++k)
        {
            bits[k] = color;
        }
        tex->UnlockLevel(i);
        w = (w + 1) >> 1;
        mipH = (mipH + 1) >> 1;
        count = w * mipH;
    }
    reference.handle->Get()->SetNativeTexture(tex);
}

// FUNCTION: 0x008453F0
const ECBase::ECString &TexManager::TextureManager::FindNameByTexture(const TexturePtr &texture)
{
    Multithreading::ScopedLock lock(&mutexB0, true);
    TextureMap::Iterator entry;
    entry.valid = false;
    if (texture.target)
    {
        for (BeginTextureMap(textures, entry); entry.valid; textures.Next(entry))
        {
            if (textures.Value(entry) == texture)
            {
                return entry.valid ? entry.it->first : textures.name;
            }
        }
        for (BeginTextureMap(names, entry); entry.valid; names.Next(entry))
        {
            if (names.Value(entry) == texture)
            {
                return entry.valid ? entry.it->first : names.name;
            }
        }
    }
    return g_emptyString;
}

// From src/Rendering/0x008455E0_TexManager_DDSResourceHelper_FreeResource.cpp
// FUNCTION: 0x008455E0
void TexManager::DDSResourceHelper::FreeResource(void *holder, unsigned a, unsigned b)
{
    if (holder != 0)
    {
        static_cast<TexManager::TextureManager::TexturePtr *>(holder)->Release();
        ::operator delete(holder);
    }
}

// FUNCTION: 0x00845600
SSP TexManager::TextureManager::FindCachedTexture(const ECBase::ECString &name)
{
    SSP out(0);
    TextureMap::FindResult result = textures.Find(name);
    if (result.found)
    {
        const SSP &value = result.it->second;
        out = value;
    }
    else
    {
        out = names.GetOrDefault(name);
    }
    if (out.target != 0)
    {
        out.MakeStrong();
    }
    return out;
}

// From src/Rendering/0x008456D0_TexManager_MakeTextureHandle.cpp
// FUNCTION: 0x008456D0
SSP TexManager::TextureManager::MakeTextureHandle(const void *ddsData, unsigned int size, void *existingHandle,
                                                  int flag)
{
    Graphics::GraphicsDriver *device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (existingHandle == 0)
    {
        SSP local(existingHandle);
        Graphics::TextureInternal *r = static_cast<Graphics::TextureInternal *>(MakeTexture(
            static_cast<const DDSFileHeader *>(ddsData), reinterpret_cast<const void *>(size), device, flag));
        if (r != 0)
        {
            Graphics::Texture *target = new Graphics::Texture();
            local = target;
            local.Get()->SetNativeTexture(r);
        }
        return local;
    }
    else
    {
        ((SSP *)existingHandle)->Get()->ReleaseNative();
        Graphics::TextureInternal *r = static_cast<Graphics::TextureInternal *>(MakeTexture(
            static_cast<const DDSFileHeader *>(ddsData), reinterpret_cast<const void *>(size), device, flag));
        ((SSP *)existingHandle)->Get()->SetNativeTexture(r);
        if (r == 0)
        {
            *(SSP *)existingHandle = (Graphics::Texture *)0;
        }
        return *static_cast<SSP *>(existingHandle);
    }
}

// FUNCTION: 0x00845820
SSP TexManager::TextureManager::LoadTGA(const void *data, TexturePtr *existing, int flags)
{
    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *driver = manager->GetCurrentDriver();
    if (existing == 0)
    {
        Graphics::Texture *texture = new Graphics::Texture();
        Graphics::TextureInternal *native = CreateTextureFromTGA(const_cast<void *>(data), driver);
        texture->SetNativeTexture(native);
        return SSP(texture);
    }
    existing->Get()->ReleaseNative();
    Graphics::TextureInternal *native = CreateTextureFromTGA(const_cast<void *>(data), driver);
    existing->Get()->SetNativeTexture(native);
    return *existing;
}

// FUNCTION: 0x00845910
SSP TexManager::TextureManager::LoadWithD3DX(const void *data, unsigned int size, TexturePtr *existing, int flags)
{
    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *driver = manager->GetCurrentDriver();
    SSP local(0);
    if (existing == 0)
    {
        Graphics::Texture2D *native = driver->CreateTextureFromMemory(data, size);
        if (native != 0)
        {
            Graphics::Texture *texture = new Graphics::Texture();
            texture->SetNativeTexture(native);
            local = texture;
        }
        else
        {
            return SSP(0);
        }
    }
    else
    {
        existing->Get()->ReleaseNative();
        Graphics::Texture2D *native = driver->CreateTextureFromMemory(data, size);
        existing->Get()->SetNativeTexture(native);
        local = *existing;
    }
    return local;
}

// FUNCTION: 0x00845A50
void TexManager::TextureManager::PruneTextureCache()
{
    TexturePtr missing = FindCachedTexture(g_defaultMissingTextureName);
    TextureMap::Iterator entry;
    textures.Begin(entry);
    while (entry.valid)
    {
        TexturePtr &value = const_cast<TexturePtr &>(textures.Value(entry));
        TextureMap::Iterator current;
        current.it = entry.it;
        current.valid = entry.valid;
        textures.Next(entry);
        if (value.target == 0)
        {
            if (current.valid)
                textures.map.erase(reinterpret_cast<TextureMap::Map::iterator &>(current.it));
        }
        else if (value == missing)
        {
            ECBase::ECString &name = current.valid ? const_cast<ECBase::ECString &>(current.it->first) : textures.name;
            if (!name.EqualsNoCase(g_defaultMissingTextureName))
            {
                if (current.valid)
                    textures.map.erase(reinterpret_cast<TextureMap::Map::iterator &>(current.it));
            }
        }
    }
}

TexManager::TextureManager *TexManager::TextureManager::s_instance;

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void TexManager::TextureManager::NoOp()
{
}

// From
// src/Rendering/0x00845BE0_TexManager_TextureManager_GetResourceTexture.cpp
// FUNCTION: 0x00845BE0
TexManager::TextureManager::TexturePtr TexManager::TextureManager::GetResourceTexture(Resources *resource)
{
    void *d = resource->Data();
    if (d == 0)
    {
        return TexturePtr(0);
    }
    return *static_cast<TexturePtr *>(resource->Data());
}

// FUNCTION: 0x00845C30
TexManager::TextureManager::~TextureManager()
{
    Shutdown();
}

// FUNCTION: 0x00845D00
void TexManager::TextureManager::AddNamedTexture(const ECBase::ECString &name, const TexturePtr &texture)
{
    if (texture.target != 0)
    {
        TextureMap::Map &entries = textures.map;
        SSP &entry = entries[name];
        entry = texture;
        entries[name].MakeWeak();
    }
}

// FUNCTION: 0x00845D40
void TexManager::TextureManager::AddCreatedTexture(const ECBase::ECString &name, const TexturePtr &texture)
{
    if (texture.target != 0)
    {
        TextureMap::Map &entries = names.map;
        SSP &entry = entries[name];
        entry = texture;
        entries[name].MakeWeak();
    }
}

// FUNCTION: 0x00845D80
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::Load(const ECBase::ECString &name,
                                                                                     int flags,
                                                                                     unsigned char allowAsync)
{
    if (flags == 0)
    {
        if (!g_graphics->f_c8)
        {
            flags = 1;
        }
        if (!g_asyncLoadingEnabled)
        {
            flags = 1;
        }
    }

    ECBase::ECString lowerName = name.ToLowerAscii();
    int dot = lowerName.find(L'.', 0);
    if (dot != -1)
    {
        lowerName = lowerName.CheckedSubstring(0, dot);
    }

    Multithreading::ScopedLock lock(&mutexB0, true);
    Multithreading::SynchSafePointer<Graphics::Texture> cached = FindCachedTexture(lowerName);
    if (cached.target != 0)
    {
        return cached;
    }

    unsigned int threadId = ::GetCurrentThreadId();
    if (!lowerName.empty())
    {
        for (int i = 0; i < 2; ++i)
        {
            unsigned int ownerId = *g_threadLoadingSlots[i];
            if (ownerId != threadId && g_threadLoadingNames[i].EqualsNoCase(lowerName))
            {
                do
                {
                    lock.Unlock();
                    Multithreading::Yield();
                    lock.Lock(-1);
                } while (g_threadLoadingNames[i].EqualsNoCase(lowerName));
                Multithreading::SynchSafePointer<Graphics::Texture> found = FindCachedTexture(lowerName);
                return found;
            }
        }
    }

    SetThreadLoadingName(threadId, lowerName);
    lock.Unlock();

    Multithreading::SynchSafePointer<Graphics::Texture> result(0);
    if (name.empty())
    {
        result = new Graphics::Texture();
        result.Get()->SetNativeTexture(submitResource);
        result.Get()->ownsNative = false;
    }
    else
    {
        Resources res;
        ECBase::ECString resName(name);
        if (resName.find(L'.', 0) == (unsigned int)-1)
        {
            static ECBase::ECString s_extensions[4] = {g_imageExtensionDds, g_imageExtensionTga, g_imageExtensionPng,
                                                       g_imageExtensionJpg};
            for (unsigned int i = 0; i < 4; ++i)
            {
                resName = name + s_extensions[i];
                res = Resources::FindNoWait(resName, DAT_00AF0468);
                if (res.resource != 0)
                {
                    break;
                }
            }
        }
        else
        {
            res = Resources::FindNoWait(resName, DAT_00AF0468);
        }

        if (res.resource != 0)
        {
            bool canAsync = false;
            if (allowAsync != 0)
            {
                bool isGraphicsThread = (::GetCurrentThreadId() == g_graphicsThreadId);
                bool loadingScreen = g_graphics->GetByte_0x16C();
                bool inMenu =
                    g_clientExoApp != 0 && (g_clientExoApp->GetGameMode() == 0 || g_clientExoApp->GetGameMode() == 1);
                if (field_0xa8 != 0 && g_asyncLoadingEnabled && isGraphicsThread && (loadingScreen || inMenu) &&
                    !res.SourceIsRim())
                {
                    canAsync = true;
                }
            }
            if (canAsync)
            {
                result = pendingLoads->QueueLoad(&resName, flags, res);
            }
            else
            {
                Resources::WaitLoaded(&res);
                result = LoadTextureResource(resName, &res, 0, flags);
            }
        }
        else
        {
            if (lowerName != &g_defaultMissingTextureName)
            {
                result = Load(g_defaultMissingTextureName, flags, 0);
            }
        }
    }

    lock.Lock(-1);
    if (result.target != 0)
    {
        AddNamedTexture(lowerName, result);
    }
    SetThreadLoadingName(threadId, L"");
    lock.Unlock();

    return result;
}

// FUNCTION: 0x00846460
SSP TexManager::TextureManager::CreateTexture(const ECBase::ECString &name, int width, int height, int mipLevels,
                                              int usage, int format)
{
    Multithreading::ScopedLock lock(&mutexB0, true);
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    SSP found = FindCachedTexture(name);
    if (found.target)
    {
        return SSP(0);
    }
    Graphics::Texture2D *native = driver->CreateTexture2D(width, height, mipLevels, usage, format, 1);
    SSP texture(new Graphics::Texture());
    texture.Get()->SetNativeTexture(native);
    if (texture.target)
    {
        AddCreatedTexture(name, texture);
        return texture;
    }
    return SSP(0);
}

// FUNCTION: 0x008465E0
void TexManager::TextureManager::AssignDefaultTexture(TexturePtr &texture)
{
    if (defaultTexture.target == 0)
    {
        defaultTexture = Load(defaultTextureName, 1, 0);
        defaultTexture.MakeWeak();
    }
    Graphics::TextureInternal *native = defaultTexture.Get()->GetNativeTexture();
    texture.Get()->SetOverrideTexture(native);
}

// FUNCTION: 0x00846680
void TexManager::TextureManager::GetMemoryFootprint(int *total, int *video)
{
    Multithreading::ScopedLock lock(&mutexB0, true);
    *total = 0;
    *video = 0;
    TexturePtr missing = Load(g_defaultMissingTextureName, 1, 0);
    Graphics::TextureInternal *missingNative = missing.Get()->GetNativeTexture();
    unsigned char countedMissing = 0;
    int textureTotal, textureVideo;
    TextureMap::Iterator entry;
    for (textures.Begin(entry); entry.valid; textures.Next(entry))
    {
        *total += (entry.valid ? entry.it->first : textures.name).length() * 2;
        const TexturePtr &texture = textures.Value(entry);
        if (texture.target)
        {
            if (const_cast<TexturePtr &>(texture).Get()->GetNativeTexture() == missingNative)
            {
                if (countedMissing == 1)
                {
                    continue;
                }
                countedMissing = 1;
            }
            const_cast<TexturePtr &>(texture).Get()->GetMemoryFootprint(&textureTotal, &textureVideo);
            *total += textureTotal;
            *video += textureVideo;
        }
    }
    for (names.Begin(entry); entry.valid;)
    {
        *total += (entry.valid ? entry.it->first : textures.name).length() * 2;
        const TexturePtr &texture = names.Value(entry);
        if (texture.target)
        {
            if (const_cast<TexturePtr &>(texture).Get()->GetNativeTexture() == missingNative)
            {
                if (countedMissing == 1)
                {
                    textures.Next(entry);
                    continue;
                }
                countedMissing = 1;
            }
            const_cast<TexturePtr &>(texture).Get()->GetMemoryFootprint(&textureTotal, &textureVideo);
            *total += textureTotal;
            *video += textureVideo;
        }
        names.Next(entry);
    }
}

// FUNCTION: 0x00846990
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::LoadTextureFile(ECBase::ECString *path,
                                                                                                int flags)
{
    Multithreading::SynchSafePointer<Graphics::Texture> result(0);
    ECFileAccess::FileAccess file(*path, DAT_00AF0444, DAT_00AF0458, 2);
    if (file.handle != (void *)-1)
    {
        unsigned int size = file.Size();
        unsigned int size2 = file.Size();
        char *buf = new char[size2];
        if (buf != 0 && file.Read(buf, size, 1) == size)
        {
            switch (GetImageFormat(path))
            {
            case 0:
            case 4:
                result = MakeTextureHandle(buf, size, 0, flags);
                break;
            case 1:
                result = LoadTGA(buf, 0, flags);
                break;
            case 2:
            case 3:
                result = LoadWithD3DX(buf, size, 0, flags);
                break;
            default:
                break;
            }
        }
        delete[] buf;
    }
    if (result.target == 0)
    {
        result = Load(g_defaultMissingTextureName, flags, 0);
    }
    return result;
}

// FUNCTION: 0x00846B90
TexManager::TextureManager::TexturePtr TexManager::TextureManager::LoadTextureResource(const ECBase::ECString &name,
                                                                                       Resources *resource,
                                                                                       TexturePtr *existing, int flag)
{
    TexturePtr result(0);
    ECBase::ECString path;
    if (flag75 == 1)
    {
        if (existing)
        {
            AssignDefaultTexture(*existing);
            return *existing;
        }
    }
    else if (existing)
    {
        existing->Get()->SetOverrideTexture(0);
    }
    path = name;
    int fmt = GetImageFormat(&path);
    if ((unsigned char)resource->LockSource())
    {
        void *data = resource->Data();
        if (data)
        {
            switch (fmt)
            {
            case 0:
            case 4:
                result = (GetResourceTexture(resource));
                if (existing && existing->target && result.target)
                {
                    if (existing->Get()->GetNativeTexture() != result.Get()->GetNativeTexture())
                    {
                        existing->Get()->ReleaseNative();
                        existing->Get()->SetNativeTexture(result.Get()->GetNativeTexture());
                        result.Get()->SetNativeTexture(0);
                        result = (*existing);
                    }
                }
                break;
            case 1:
                result = (LoadTGA(data, existing, flag));
                break;
            case 2:
            case 3:
                result = (LoadWithD3DX(data, resource->Size(), existing, flag));
                break;
            }
            resource->Size();
        }
        resource->UnlockSource();
    }
    if (flag74 == 1 && result.target)
    {
        TextureReference ref = {&result};
        TexManager::ColorizeMipLevels(this, ref);
    }
    return result;
}

// FUNCTION: 0x00846E50
void TexManager::TextureManager::ReloadTextures(bool all)
{
    Multithreading::ScopedLock lock(&mutexB0, true);
    texturePool->RecreateTextures();
    if (g_graphics->f_c8)
    {
        ECResMan::Manager()->LoadRimTextures();
    }

    const unsigned count = textures.map.size();
    const TextureMap *map = &textures;
    TextureMap::Iterator entry;
    if (count == 0)
    {
        entry.valid = false;
    }
    else
    {
        entry.it = map->map.begin();
        entry.valid = true;
    }
    for (; entry.valid; textures.Next(entry))
    {
        TexturePtr &texture = const_cast<TexturePtr &>(textures.Value(entry));
        if (texture.target &&
            (!all || (texture.Get()->GetNativeTexture() && !texture.Get()->GetNativeTexture()->HasDeviceTexture())))
        {
            const ECBase::ECString &name = entry.valid ? entry.it->first : textures.name;
            ECBase::ECString resourceName(name);
            if (resourceName.find(L'.', 0) == -1u)
            {
                resourceName.append(L".dds");
            }
            Resources resource = Resources::Find(resourceName, DAT_00AF046C);
            if (resource.resource)
            {
                LoadTextureResource(name, &resource, &texture, 1);
            }
        }
    }

    texturePool->RecreateTextures();
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    if (graphics && graphics->GetScaleformRenderer())
    {
        graphics->GetScaleformRenderer()->RefreshTextureHandles();
    }
}

// FUNCTION: 0x008470B0
TexManager::TextureManager::TextureManager()
    : textures(TexturePtr(0)), names(TexturePtr(0)), textureHandles(0), flag74(0), flag75(0), defaultTexture(0),
      field_0xa8(1), flagA9(0), mutexB0(true, 0)
{
    mipSkip = g_textureQuality != 0 ? 1 : 2;
    defaultTexture = static_cast<Graphics::Texture *>(0);
    defaultTextureName = g_defaultMissingTextureName;
    mutexB0.SetLockLevel(14);
    DDSResourceHelper *helper = new DDSResourceHelper();
    Resource::RegisterProcessor(&g_ddsExtension, helper);
    texturePool = new TexturePool();
    pendingLoads = new PendingLoads();

    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetDirectDriver());
    submitResource = driver->CreateTexture2D(1, 1, 1, 0, 3, 1);
    RECT rect = {0, 0, 1, 1};
    Graphics::LockedRect locked;
    static_cast<Graphics::Texture2D *>(submitResource)->LockLevel(0, &rect, &locked, 0);
    *static_cast<int *>(locked.bits) = 0;
    static_cast<Graphics::Texture2D *>(submitResource)->UnlockLevel(0);
}

// From src/Rendering/0x008472C0_TexManager_TextureManager_Get.cpp
// FUNCTION: 0x008472C0
TexManager::TextureManager *TexManager::TextureManager::Get()
{
    TextureManager *result = s_instance;
    if (s_instance == 0)
    {
        result = new TextureManager();
        s_instance = result;
    }
    g_textureManagerCreated = 1;
    return result;
}

// FUNCTION: 0x00847330
SSP TexManager::TextureManager::CreateRenderTarget(const ECBase::ECString *name, int width, int height, int mipLevels,
                                                   int format, unsigned char clear, unsigned char flagA,
                                                   unsigned char flagB)
{
    Multithreading::ScopedLock lock(&mutexB0, true);
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (!driver)
    {
        return SSP(0);
    }
    SSP texture = CreateTexture(*name, width, height, mipLevels, 8, format);
    if (!texture.target)
    {
        return SSP(0);
    }
    if (flagB)
    {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.bottom = height;
        rect.right = width;
        Graphics::LockedRect locked;
        Graphics::Texture2D *surface = static_cast<Graphics::Texture2D *>(texture.Get()->GetNativeTexture());
        surface->LockLevel(0, &rect, &locked, 0);
        memset(locked.bits, 0, locked.pitch * height);
        surface->UnlockLevel(0);
    }

    int mode = flagA ? 1 : (clear ? 2 : 0);
    Graphics::RenderTarget *target = driver->CreateTextureRenderTarget(texture.Get()->GetNativeTexture(), mode, 0x1c);
    texture.Get()->GetNativeTexture()->nativeTexture = target;
    return texture;
}

// FUNCTION: 0x008474F0
int TexManager::GetTextureWidth(const ECBase::ECString &name)
{
    TextureManager *manager = TextureManager::Get();
    TextureManager::TexturePtr texture = manager->FindCachedTexture(name);
    if (!texture.target)
        return -1;
    Graphics::TextureInternal *native = texture.Get()->GetNativeTexture();
    if (native)
        return native->GetWidth();
    return -1;
}

// FUNCTION: 0x008475B0
int TexManager::GetTextureHeight(const ECBase::ECString &name)
{
    TextureManager *manager = TextureManager::Get();
    TextureManager::TexturePtr texture = manager->FindCachedTexture(name);
    if (!texture.target)
        return -1;
    Graphics::TextureInternal *native = texture.Get()->GetNativeTexture();
    if (native)
        return native->GetHeight();
    return -1;
}

// From src/Rendering/0x00847670_TexManager_DDSResourceHelper_LoadResource.cpp
// FUNCTION: 0x00847670
bool __stdcall TexManager::DDSResourceHelper::LoadResource(void *ddsBytes, unsigned size, void **outObject,
                                                           unsigned *outObjectSize)
{
    unsigned char bl = g_graphics->f_c8;
    TexManager::TextureManager::TexturePtr *h = new TexManager::TextureManager::TexturePtr(0);
    *h = TexManager::TextureManager::Get()->MakeTextureHandle(this, (unsigned int)ddsBytes, 0, bl == 0);
    if (h->target != 0)
    {
        *outObject = h;
        *outObjectSize = 8;
        return true;
    }
    delete h;
    return false;
}

// FUNCTION: 0x00847770
void TexManager::PreloadTexture(TextureManager::TexturePtr *resource, const void *data, unsigned size)
{
    if (resource && data && resource->target)
        TextureManager::Get()->MakeTextureHandle(data, size, resource, false);
}

// FUNCTION: 0x004F7140 WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::GetOrDefault
