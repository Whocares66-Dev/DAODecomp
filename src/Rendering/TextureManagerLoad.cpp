#include "Resources.h"
#include "TexManager.h"
#include "TexManager/PendingLoads.h"
#include "Graphics/Texture.h"
#include "Multithreading/ScopedLock.h"
#include "Eclipse/IGraphicsInternal.h"
#include "CClientExoApp.h"
#include "ECFileAccess/FileAccess.h"

namespace TexManager
{
extern bool g_asyncLoadingEnabled;
extern unsigned int *g_threadLoadingSlots[2];
extern ECBase::ECString g_threadLoadingNames[2];
} // namespace TexManager

extern Eclipse::IGraphicsInternal *g_graphics;
extern const unsigned int DAT_00AF0468;
extern ECBase::ECString g_defaultMissingTextureName;
extern ECBase::ECString g_imageExtensionDds;
extern ECBase::ECString g_imageExtensionTga;
extern ECBase::ECString g_imageExtensionPng;
extern ECBase::ECString g_imageExtensionJpg;

// NONMATCHING: 8 bytes differ; two register loads swap places (mov esi,[esp+0x18] / mov edi,[esp+0x38]) twice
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
            if (ownerId != threadId && g_threadLoadingNames[i].EqualsNoCase(&lowerName))
            {
                do
                {
                    lock.Unlock();
                    Multithreading::Yield();
                    lock.Lock(-1);
                } while (g_threadLoadingNames[i].EqualsNoCase(&lowerName));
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
                res = Resources::FindNoWait(&resName, DAT_00AF0468);
                if (res.resource != 0)
                {
                    break;
                }
            }
        }
        else
        {
            res = Resources::FindNoWait(&resName, DAT_00AF0468);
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
