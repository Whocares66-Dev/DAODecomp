#include "TexManager/PendingLoads.h"
#include "TexManager/TextureManager.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/Texture.h"
#include "Graphics/Texture2D.h"
#include "Graphics.h"
#include "Multithreading/ScopedLock.h"
#include "Resource.h"
#include "Renderer/ScaleformRenderer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "TexManager/TexturePool.h"
#include "TexManager/DDSResourceHelper.h"
#include "Stub.h"
#include "ECFileAccess/FileAccess.h"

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

template <> bool SSP::operator==(const SSP &other) const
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

ECBase::ECString g_defaultMissingTextureName(L"default_missing");
extern ECBase::ECString g_emptyString;
ECBase::ECString g_ddsExtension(L"dds");
extern int g_textureQuality;
extern unsigned char g_textureManagerCreated;
extern Eclipse::IGraphicsInternal *g_graphics;
extern const unsigned int DAT_00AF0444;
extern const unsigned int DAT_00AF0458;
extern const unsigned int DAT_00AF046C;

// From src/Rendering/0x00844F10_TexManager_TextureManager_DestroyInstance.cpp
// FUNCTION: 0x00844F10
void TexManager::TextureManager::DestroyInstance()
{
    if (s_instance != 0)
    {
        delete s_instance;
        s_instance = 0;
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
    reinterpret_cast<Stub *>(&mutexB0)->NoOp_4(14);
    DDSResourceHelper *helper = new DDSResourceHelper();
    Resource::RegisterProcessor(&g_ddsExtension, helper);
    texturePool = new TexturePool();
    pendingLoads = new PendingLoads();

    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetDirectDriver());
    submitResource = driver->CreateTexture2D(1, 1, 1, 0, 3, 1);
    RECT rect = {0, 0, 1, 1};
    Graphics::LockedRect locked;
    static_cast<Graphics::Texture2D *>(submitResource)->LockLevel(0, reinterpret_cast<int *>(&rect), &locked, 0);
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
        surface->LockLevel(0, reinterpret_cast<int *>(&rect), &locked, 0);
        memset(locked.bits, 0, locked.pitch * height);
        surface->UnlockLevel(0);
    }

    int mode = flagA ? 1 : (clear ? 2 : 0);
    Graphics::RenderTarget *target = driver->CreateTextureRenderTarget(texture.Get()->GetNativeTexture(), mode, 0x1c);
    texture.Get()->GetNativeTexture()->nativeTexture = target;
    return texture;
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
